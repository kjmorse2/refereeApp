#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>

#include "../SoccerFieldLib/soccerfield.h"

class SoccerFieldWidget;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/// \brief Main application window hosting the soccer field simulation demo.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /// \brief Constructs the main window and initializes demo wiring.
    explicit MainWindow(QWidget *parent = nullptr);
    /// \brief Destroys the main window and generated UI.
    ~MainWindow() override;

private slots:
    /// \brief Advances the simulation one timer tick and updates UI state.
    void onSimulationStep();
    /// \brief Restarts the scenario when replay is requested.
    void onReplayRequested();

private:
    /// \brief Loads the configured out-of-bounds scenario from JSON.
    void setupOutOfBoundsScenario();
    /// \brief Starts timer-driven simulation for the provided duration.
    void startSimulation(float durationSeconds);

    /// \brief Generated UI object from Qt Designer form.
    Ui::MainWindow *ui;
    /// \brief Underlying field model used by the widget.
    SoccerFieldModel m_fieldModel;
    /// \brief Visual widget rendering the simulation.
    SoccerFieldWidget* m_fieldWidget;
    /// \brief Fixed-interval timer driving simulation updates.
    QTimer m_simulationTimer;
    /// \brief Fixed time step applied to each simulation tick.
    float m_timeStepSeconds;
    /// \brief Remaining simulated time before auto-stop.
    float m_simulationTimeRemaining;
    /// \brief Most recent run duration used for replay.
    float m_maxSimulationDuration;
    /// \brief Scene-configured duration used when starting a fresh replay cycle.
    float m_sceneDurationSeconds;
};
#endif // MAINWINDOW_H
