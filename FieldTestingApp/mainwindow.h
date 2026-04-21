/*
    @Date: 04/20/2026
    @Description: Main window for the FieldTestingApp demonstration application.\n                 Hosts the soccer field simulation widget and manages scene loading/playback.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QRectF>
#include <QTimer>

#include "../SoccerFieldLib/soccerfield.h"
#include "../SoccerFieldLib/soccerfieldwidget.h"

class SoccerFieldWidget;
class QAction;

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
    /// \brief Constructs the main window and initializes demo wiring.    /// \\param parent - parent widget    explicit MainWindow(QWidget *parent = nullptr);
    /// \brief Destroys the main window and generated UI.
    ~MainWindow() override;

private slots:
    /// \brief Advances the simulation one timer tick and updates UI state.
    void onSimulationStep();
    /// \brief Restarts the current scene when replay is requested.
    void onReplayRequested();
    /// \brief Toggles simulation running state.
    void onPlayPauseRequested();
    /// \brief Resets scene to the last loaded JSON state.
    void onResetRequested();
    /// \brief Saves the current scene state back to its source file.
    void onSaveRequested();

private:
    /// \brief Loads the configured scene from JSON.
    bool loadConfiguredScene();
    /// \brief Applies scene bytes to model and view config.
    bool applySceneBytes(const QByteArray& sceneBytes, QString* errorMessage = nullptr);
    /// \brief Creates toolbar actions for scene playback controls.
    void setupPlaybackToolbar();
    /// \brief Updates playback actions based on simulation activity.
    void refreshPlaybackUiState();
    /// \brief Serializes the current scene to JSON for persistence.
    QByteArray buildSceneJsonBytes() const;
    /// \brief Starts timer-driven simulation for the provided duration.
    void startSimulation(float durationSeconds);
    /// \brief Stops the simulation timer.
    void stopSimulation();

    /// \brief Generated UI object from Qt Designer form.
    Ui::MainWindow *ui;
    /// \brief Underlying field model used by the widget.
    SoccerFieldModel m_fieldModel;
    /// \brief Visual widget rendering the simulation.
    SoccerFieldWidget* m_fieldWidget;
    /// \brief Fixed-interval timer driving simulation updates.
    QTimer simulationTimer;
    /// \brief Fixed time step applied to each simulation tick.
    float m_timeStepSeconds;
    /// \brief Remaining simulated time before auto-stop.
    float m_simulationTimeRemaining;
    /// \brief Most recent run duration used when replaying.
    float m_maxSimulationDuration;
    /// \brief Scene-configured duration used when starting a fresh replay cycle.
    float m_sceneDurationSeconds;
    /// \brief Absolute path of the currently loaded scene JSON file.
    QString m_loadedScenePath;
    /// \brief In-memory copy of last loaded or saved scene bytes for reset.
    QByteArray m_loadedSceneBytes;
    /// \brief Last parsed view orientation for save/export symmetry.
    FieldOrientation m_sceneOrientation;
    /// \brief Last parsed normalized focus region for save/export symmetry.
    QRectF m_sceneFocusRegionNormalized;
    /// \brief Last parsed window title for save/export symmetry.
    QString m_sceneWindowTitle;
    /// \brief Last parsed boundary mode for save/export symmetry.
    BoundaryMode m_sceneBoundaryMode;
    /// \brief Toolbar action used to play or pause simulation.
    QAction* m_playPauseAction;
    /// \brief Toolbar action used to reset the current scene state.
    QAction* m_resetAction;
    /// \brief Toolbar action used to persist the current scene state.
    QAction* m_saveAction;
};
#endif // MAINWINDOW_H
