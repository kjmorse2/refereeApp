#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "../SoccerFieldLib/soccerfieldwidget.h"

#include <QCoreApplication>
#include <QDir>
#include <QRectF>
#include <QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_fieldModel(105.0f, 68.0f)
    , m_fieldWidget(new SoccerFieldWidget(this))
    , m_timeStepSeconds(1.0f / 60.0f)
    , m_simulationTimeRemaining(0.0f)
    , m_maxSimulationDuration(0.0f)
    , m_outOfBoundsReported(false)
{
    ui->setupUi(this);

    setCentralWidget(m_fieldWidget);
    m_fieldWidget->setModel(&m_fieldModel);
    m_fieldWidget->setOrientation(FieldOrientation::Horizontal);
    m_fieldWidget->setFocusRegionNormalized(QRectF(0.38, 0.0, 0.24, 0.34));
    m_fieldWidget->setReplayEnabled(false);

    connect(&m_simulationTimer, &QTimer::timeout, this, &MainWindow::onSimulationStep);
    connect(m_fieldWidget, &SoccerFieldWidget::replayRequested, this, &MainWindow::onReplayRequested);
    m_simulationTimer.setInterval(16);

    setupOutOfBoundsScenario();
    startSimulation(5.0f);
}

void MainWindow::onSimulationStep()
{
    m_fieldModel.step(m_timeStepSeconds);
    m_fieldWidget->refresh();

    // Keep a deterministic wall-clock-like simulation budget for this run.
    m_simulationTimeRemaining -= m_timeStepSeconds;
    if (!m_outOfBoundsReported && m_fieldModel.isBallOutOfBounds()) {
        m_outOfBoundsReported = true;
        if (m_fieldModel.didBallTouchPlayer()) {
            statusBar()->showMessage("Ball out of bounds after player contact", 2000);
        } else {
            statusBar()->showMessage("Ball out of bounds without player contact", 2000);
        }
    }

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
    startSimulation(m_maxSimulationDuration > 0.0f ? m_maxSimulationDuration : 5.0f);
}

void MainWindow::setupOutOfBoundsScenario()
{
    setWindowTitle("Field Testing App - Scene Loader Demo");

    const QString appDir = QCoreApplication::applicationDirPath();
    // Resolve scene path relative to build output directory.
    const QString scenePath = QDir(appDir).filePath("../../scene_kick_demo.json");

    QString errorMessage;
    if (!m_fieldModel.loadSceneFromJsonFile(scenePath, &errorMessage)) {
        statusBar()->showMessage(QString("Scene load failed: %1").arg(errorMessage), 0);
        m_fieldWidget->setReplayEnabled(false);
        return;
    }

    statusBar()->showMessage("Loaded scene from JSON", 2500);
    m_fieldWidget->refresh();
}

void MainWindow::startSimulation(float durationSeconds)
{
    m_maxSimulationDuration = durationSeconds;
    m_simulationTimeRemaining = durationSeconds;
    m_outOfBoundsReported = false;
    m_fieldWidget->setReplayEnabled(false);
    m_simulationTimer.start();
}

MainWindow::~MainWindow()
{
    delete ui;
}
