#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "../SoccerFieldLib/soccerfieldwidget.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QRectF>
#include <QString>

namespace {

struct SceneViewConfig
{
    FieldOrientation orientation = FieldOrientation::Horizontal;
    QRectF focusRegionNormalized = QRectF(0.0, 0.0, 1.0, 1.0);
    float simulationDurationSeconds = 5.0f;
    QString windowTitle;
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
{
    ui->setupUi(this);

    setCentralWidget(m_fieldWidget);
    m_fieldWidget->setModel(&m_fieldModel);
    m_fieldWidget->setReplayEnabled(false);

    connect(&m_simulationTimer, &QTimer::timeout, this, &MainWindow::onSimulationStep);
    connect(m_fieldWidget, &SoccerFieldWidget::replayRequested, this, &MainWindow::onReplayRequested);
    m_simulationTimer.setInterval(16);

    setupOutOfBoundsScenario();
    startSimulation(m_sceneDurationSeconds);
}

void MainWindow::onSimulationStep()
{
    m_fieldModel.step(m_timeStepSeconds);
    m_fieldWidget->refresh();

    // Keep a deterministic wall-clock-like simulation budget for this run.
    m_simulationTimeRemaining -= m_timeStepSeconds;

    if (m_simulationTimeRemaining <= 0.0f) {
        statusBar()->showMessage("Simulation finished", 0);
        m_simulationTimer.stop();
        // Replay is only available after the configured run duration completes.
        m_fieldWidget->setReplayEnabled(true);
    }
}

void MainWindow::onReplayRequested()
{
    // Rebuild initial scene state and replay for the same configured duration.
    setupOutOfBoundsScenario();
    startSimulation(m_sceneDurationSeconds);
}

void MainWindow::setupOutOfBoundsScenario()
{
    const QString appDir = QCoreApplication::applicationDirPath();
    // Resolve scene path relative to build output directory.
    // Placeholder: update this relative path to whichever visual you want to test.
    const QString sceneRelativePath = "../../json_visuals/Topic2/Explinations/attacker_throw_in.json";
    const QString scenePath = QDir(appDir).filePath(sceneRelativePath);

    QFile sceneFile(scenePath);
    if (!sceneFile.open(QIODevice::ReadOnly)) {
        statusBar()->showMessage(
            QString("Scene load failed: unable to open %1 (update sceneRelativePath in setupOutOfBoundsScenario)")
                .arg(scenePath),
            0);
        m_fieldWidget->setReplayEnabled(false);
        return;
    }

    const QByteArray sceneBytes = sceneFile.readAll();
    QJsonParseError parseError;
    const QJsonDocument sceneDocument = QJsonDocument::fromJson(sceneBytes, &parseError);
    if (parseError.error != QJsonParseError::NoError || !sceneDocument.isObject()) {
        statusBar()->showMessage(QString("Scene load failed: invalid JSON (%1)").arg(parseError.errorString()), 0);
        m_fieldWidget->setReplayEnabled(false);
        return;
    }

    SceneViewConfig viewConfig;
    QString viewError;
    if (!parseSceneViewConfig(sceneDocument.object(), &viewConfig, &viewError)) {
        statusBar()->showMessage(QString("Scene load failed: %1").arg(viewError), 0);
        m_fieldWidget->setReplayEnabled(false);
        return;
    }

    QString errorMessage;
    if (!m_fieldModel.loadSceneFromJson(sceneBytes, &errorMessage)) {
        statusBar()->showMessage(QString("Scene load failed: %1").arg(errorMessage), 0);
        m_fieldWidget->setReplayEnabled(false);
        return;
    }

    m_fieldWidget->setOrientation(viewConfig.orientation);
    m_fieldWidget->setFocusRegionNormalized(viewConfig.focusRegionNormalized);
    m_sceneDurationSeconds = viewConfig.simulationDurationSeconds;
    if (!viewConfig.windowTitle.isEmpty()) {
        setWindowTitle(viewConfig.windowTitle);
    } else {
        setWindowTitle("Field Testing App - Scene Loader Demo");
    }

    statusBar()->showMessage("Loaded scene from JSON", 2500);
    m_fieldWidget->refresh();
}

void MainWindow::startSimulation(float durationSeconds)
{
    m_maxSimulationDuration = durationSeconds;
    m_simulationTimeRemaining = durationSeconds;
    m_fieldWidget->setReplayEnabled(false);
    statusBar()->showMessage("Simulation running...", 1000);
    m_simulationTimer.start();
}

MainWindow::~MainWindow()
{
    delete ui;
}
