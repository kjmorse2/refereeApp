#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "../SoccerFieldLib/soccerfieldwidget.h"

#include <QAction>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QRectF>
#include <QString>
#include <QToolBar>

namespace {

struct SceneViewConfig
{
    FieldOrientation orientation = FieldOrientation::Horizontal;
    QRectF focusRegionNormalized = QRectF(0.0, 0.0, 1.0, 1.0);
    float simulationDurationSeconds = 5.0f;
    QString windowTitle;
    BoundaryMode boundaryMode = BoundaryMode::Contained;
};

bool parseOrientation(const QJsonValue& value, FieldOrientation* outOrientation)
{
    if (outOrientation == nullptr || !value.isString()) {
        return false;
    }

    const QString orientationText = value.toString().trimmed().toLower();
    if (orientationText == "horizontal") {
        *outOrientation = FieldOrientation::Horizontal;
        return true;
    }
    if (orientationText == "vertical") {
        *outOrientation = FieldOrientation::Vertical;
        return true;
    }
    return false;
}

bool readNormalizedRect(const QJsonValue& value, QRectF* outRect)
{
    if (outRect == nullptr || !value.isObject()) {
        return false;
    }

    const QJsonObject object = value.toObject();
    if (!object.contains("x") || !object.contains("y") ||
        !object.contains("width") || !object.contains("height")) {
        return false;
    }

    const QJsonValue x = object.value("x");
    const QJsonValue y = object.value("y");
    const QJsonValue width = object.value("width");
    const QJsonValue height = object.value("height");
    if (!x.isDouble() || !y.isDouble() || !width.isDouble() || !height.isDouble()) {
        return false;
    }

    *outRect = QRectF(x.toDouble(), y.toDouble(), width.toDouble(), height.toDouble());
    return true;
}

QString boundaryModeToString(BoundaryMode boundaryMode)
{
    return boundaryMode == BoundaryMode::Open ? "open" : "contained";
}

bool parseBoundaryMode(const QJsonValue& value, BoundaryMode* outBoundaryMode)
{
    if (outBoundaryMode == nullptr || !value.isString()) {
        return false;
    }

    const QString modeText = value.toString().trimmed().toLower();
    if (modeText == "contained") {
        *outBoundaryMode = BoundaryMode::Contained;
        return true;
    }
    if (modeText == "open") {
        *outBoundaryMode = BoundaryMode::Open;
        return true;
    }
    return false;
}

QString teamIdToString(TeamId team)
{
    return team == TeamId::Attacker ? "attacker" : "defender";
}

QString orientationToString(FieldOrientation orientation)
{
    return orientation == FieldOrientation::Vertical ? "vertical" : "horizontal";
}

bool parseSceneViewConfig(const QJsonObject& root, SceneViewConfig* outConfig, QString* errorMessage)
{
    if (outConfig == nullptr) {
        return false;
    }

    if (root.contains("view")) {
        if (!root.value("view").isObject()) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid 'view' object in scene JSON.";
            }
            return false;
        }

        const QJsonObject viewObject = root.value("view").toObject();
        if (viewObject.contains("orientation") &&
            !parseOrientation(viewObject.value("orientation"), &outConfig->orientation)) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid view.orientation. Use 'horizontal' or 'vertical'.";
            }
            return false;
        }

        if (viewObject.contains("focusRegionNormalized") &&
            !readNormalizedRect(viewObject.value("focusRegionNormalized"), &outConfig->focusRegionNormalized)) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid view.focusRegionNormalized. Use object with x, y, width, height.";
            }
            return false;
        }
    }

    if (root.contains("simulationDurationSeconds")) {
        const QJsonValue durationValue = root.value("simulationDurationSeconds");
        if (!durationValue.isDouble() || durationValue.toDouble() <= 0.0) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid simulationDurationSeconds. Use a positive number.";
            }
            return false;
        }
        outConfig->simulationDurationSeconds = static_cast<float>(durationValue.toDouble());
    }

    if (root.contains("windowTitle")) {
        const QJsonValue titleValue = root.value("windowTitle");
        if (!titleValue.isString()) {
            if (errorMessage != nullptr) {
                *errorMessage = "Invalid windowTitle. Use a string.";
            }
            return false;
        }
        outConfig->windowTitle = titleValue.toString();
    }

    if (root.contains("boundaryMode") &&
        !parseBoundaryMode(root.value("boundaryMode"), &outConfig->boundaryMode)) {
        if (errorMessage != nullptr) {
            *errorMessage = "Invalid boundaryMode. Use 'contained' or 'open'.";
        }
        return false;
    }

    return true;
}

}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_fieldModel(105.0f, 68.0f)
    , m_fieldWidget(new SoccerFieldWidget(this))
    , m_timeStepSeconds(1.0f / 60.0f)
    , m_simulationTimeRemaining(0.0f)
    , m_maxSimulationDuration(0.0f)
    , m_sceneDurationSeconds(5.0f)
    , m_sceneOrientation(FieldOrientation::Horizontal)
    , m_sceneFocusRegionNormalized(0.0, 0.0, 1.0, 1.0)
    , m_sceneBoundaryMode(BoundaryMode::Contained)
    , m_playPauseAction(nullptr)
    , m_resetAction(nullptr)
    , m_saveAction(nullptr)
{
    ui->setupUi(this);

    setCentralWidget(m_fieldWidget);
    m_fieldWidget->setModel(&m_fieldModel);
    m_fieldWidget->setReplayEnabled(false);

    connect(&m_simulationTimer, &QTimer::timeout, this, &MainWindow::onSimulationStep);
    connect(m_fieldWidget, &SoccerFieldWidget::replayRequested, this, &MainWindow::onReplayRequested);
    m_simulationTimer.setInterval(16);

    setupPlaybackToolbar();
    if (!loadConfiguredScene()) {
        refreshPlaybackUiState();
        return;
    }

    refreshPlaybackUiState();
}

void MainWindow::onSimulationStep()
{
    m_fieldModel.step(m_timeStepSeconds);
    m_fieldWidget->refresh();

    // Keep a deterministic wall-clock-like simulation budget for this run.
    m_simulationTimeRemaining -= m_timeStepSeconds;

    if (m_simulationTimeRemaining <= 0.0f) {
        statusBar()->showMessage("Simulation finished", 0);
        stopSimulation();
    }
}

void MainWindow::onReplayRequested()
{
    onResetRequested();
    const float replayDuration = (m_maxSimulationDuration > 0.0f)
        ? m_maxSimulationDuration
        : m_sceneDurationSeconds;
    startSimulation(replayDuration);
}

void MainWindow::onPlayPauseRequested()
{
    if (m_simulationTimer.isActive()) {
        stopSimulation();
        statusBar()->showMessage("Simulation paused", 1200);
        return;
    }

    startSimulation(m_sceneDurationSeconds);
}

void MainWindow::onResetRequested()
{
    stopSimulation();

    if (m_loadedSceneBytes.isEmpty()) {
        statusBar()->showMessage("Reset failed: no scene loaded", 2500);
        return;
    }

    QString errorMessage;
    if (!applySceneBytes(m_loadedSceneBytes, &errorMessage)) {
        statusBar()->showMessage(QString("Reset failed: %1").arg(errorMessage), 0);
        return;
    }

    statusBar()->showMessage("Scene reset", 1500);
}

void MainWindow::onSaveRequested()
{
    if (m_loadedScenePath.isEmpty()) {
        statusBar()->showMessage("Save failed: no scene path configured", 2500);
        return;
    }

    const QByteArray sceneBytes = buildSceneJsonBytes();
    QFile sceneFile(m_loadedScenePath);
    if (!sceneFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        statusBar()->showMessage(QString("Save failed: unable to write %1").arg(m_loadedScenePath), 0);
        return;
    }

    if (sceneFile.write(sceneBytes) < 0) {
        statusBar()->showMessage(QString("Save failed: write error for %1").arg(m_loadedScenePath), 0);
        return;
    }

    m_loadedSceneBytes = sceneBytes;
    statusBar()->showMessage(QString("Saved scene to %1").arg(m_loadedScenePath), 2200);
}

bool MainWindow::loadConfiguredScene()
{
    const QString appDir = QCoreApplication::applicationDirPath();
    // Resolve scene path relative to build output directory.
    // Placeholder: update this relative path to whichever visual you want to test.
    const QString sceneRelativePath = "../../json_visuals/Topic6/Questions/pk_5.json";
    const QString scenePath = QDir(appDir).filePath(sceneRelativePath);

    QFile sceneFile(scenePath);
    if (!sceneFile.open(QIODevice::ReadOnly)) {
        statusBar()->showMessage(
            QString("Scene load failed: unable to open %1 (update sceneRelativePath in loadConfiguredScene)")
                .arg(scenePath),
            0);
        return false;
    }

    const QByteArray sceneBytes = sceneFile.readAll();

    QString errorMessage;
    if (!applySceneBytes(sceneBytes, &errorMessage)) {
        statusBar()->showMessage(QString("Scene load failed: %1").arg(errorMessage), 0);
        return false;
    }

    m_loadedScenePath = scenePath;
    m_loadedSceneBytes = sceneBytes;

    statusBar()->showMessage(QString("Loaded scene from %1").arg(scenePath), 2500);
    return true;
}

bool MainWindow::applySceneBytes(const QByteArray& sceneBytes, QString* errorMessage)
{
    QJsonParseError parseError;
    const QJsonDocument sceneDocument = QJsonDocument::fromJson(sceneBytes, &parseError);
    if (parseError.error != QJsonParseError::NoError || !sceneDocument.isObject()) {
        if (errorMessage != nullptr) {
            *errorMessage = QString("invalid JSON (%1)").arg(parseError.errorString());
        }
        return false;
    }

    SceneViewConfig viewConfig;
    QString viewError;
    if (!parseSceneViewConfig(sceneDocument.object(), &viewConfig, &viewError)) {
        if (errorMessage != nullptr) {
            *errorMessage = viewError;
        }
        return false;
    }

    QString modelError;
    if (!m_fieldModel.loadSceneFromJson(sceneBytes, &modelError)) {
        if (errorMessage != nullptr) {
            *errorMessage = modelError;
        }
        return false;
    }

    m_sceneOrientation = viewConfig.orientation;
    m_sceneFocusRegionNormalized = viewConfig.focusRegionNormalized;
    m_sceneDurationSeconds = viewConfig.simulationDurationSeconds;
    m_sceneWindowTitle = viewConfig.windowTitle;
    m_sceneBoundaryMode = viewConfig.boundaryMode;

    m_fieldWidget->setOrientation(m_sceneOrientation);
    m_fieldWidget->setFocusRegionNormalized(m_sceneFocusRegionNormalized);
    m_fieldModel.setBoundaryMode(m_sceneBoundaryMode);

    if (!m_sceneWindowTitle.isEmpty()) {
        setWindowTitle(m_sceneWindowTitle);
    } else {
        setWindowTitle("Field Testing App - Scene Loader Demo");
    }

    m_fieldWidget->refresh();
    return true;
}

void MainWindow::setupPlaybackToolbar()
{
    QToolBar* playbackToolbar = addToolBar("Playback Controls");
    playbackToolbar->setMovable(false);

    m_playPauseAction = playbackToolbar->addAction("Play", this, &MainWindow::onPlayPauseRequested);
    m_resetAction = playbackToolbar->addAction("Reset", this, &MainWindow::onResetRequested);
    m_saveAction = playbackToolbar->addAction("Save", this, &MainWindow::onSaveRequested);
}

void MainWindow::refreshPlaybackUiState()
{
    const bool running = m_simulationTimer.isActive();

    if (m_playPauseAction != nullptr) {
        m_playPauseAction->setText(running ? "Pause" : "Play");
    }
    if (m_resetAction != nullptr) {
        m_resetAction->setEnabled(!running && !m_loadedSceneBytes.isEmpty());
    }
    if (m_saveAction != nullptr) {
        m_saveAction->setEnabled(!running && !m_loadedScenePath.isEmpty());
    }

}

QByteArray MainWindow::buildSceneJsonBytes() const
{
    QJsonObject root;
    if (!m_sceneWindowTitle.isEmpty()) {
        root.insert("windowTitle", m_sceneWindowTitle);
    } else {
        root.insert("windowTitle", windowTitle());
    }
    root.insert("simulationDurationSeconds", m_sceneDurationSeconds);

    QJsonObject viewObject;
    viewObject.insert("orientation", orientationToString(m_sceneOrientation));

    QJsonObject focusObject;
    focusObject.insert("x", m_sceneFocusRegionNormalized.x());
    focusObject.insert("y", m_sceneFocusRegionNormalized.y());
    focusObject.insert("width", m_sceneFocusRegionNormalized.width());
    focusObject.insert("height", m_sceneFocusRegionNormalized.height());
    viewObject.insert("focusRegionNormalized", focusObject);
    root.insert("view", viewObject);

    root.insert("boundaryMode", boundaryModeToString(m_fieldModel.boundaryMode()));

    const BallSnapshot ball = m_fieldModel.ball();
    QJsonObject ballObject;
    QJsonObject ballPosition;
    ballPosition.insert("x", ball.position.x);
    ballPosition.insert("y", ball.position.y);
    QJsonObject ballVelocity;
    ballVelocity.insert("x", ball.velocity.x);
    ballVelocity.insert("y", ball.velocity.y);
    ballObject.insert("position", ballPosition);
    ballObject.insert("velocity", ballVelocity);
    root.insert("ball", ballObject);

    QJsonArray playersArray;
    for (const PlayerSnapshot& player : m_fieldModel.players()) {
        QJsonObject playerObject;
        playerObject.insert("team", teamIdToString(player.team));
        playerObject.insert("number", player.number);

        QJsonObject positionObject;
        positionObject.insert("x", player.position.x);
        positionObject.insert("y", player.position.y);
        playerObject.insert("position", positionObject);

        QJsonObject velocityObject;
        velocityObject.insert("x", player.velocity.x);
        velocityObject.insert("y", player.velocity.y);
        playerObject.insert("velocity", velocityObject);

        playersArray.push_back(playerObject);
    }
    root.insert("players", playersArray);

    return QJsonDocument(root).toJson(QJsonDocument::Indented);
}

void MainWindow::startSimulation(float durationSeconds)
{
    m_maxSimulationDuration = durationSeconds;
    m_simulationTimeRemaining = durationSeconds;
    m_fieldWidget->setReplayEnabled(false);
    statusBar()->showMessage("Simulation running...", 1000);
    m_simulationTimer.start();
    refreshPlaybackUiState();
}

void MainWindow::stopSimulation()
{
    if (m_simulationTimer.isActive()) {
        m_simulationTimer.stop();
    }

    m_fieldWidget->setReplayEnabled(true);
    refreshPlaybackUiState();
}

MainWindow::~MainWindow()
{
    delete ui;
}
