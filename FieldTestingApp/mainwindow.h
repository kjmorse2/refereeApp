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

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSimulationStep();
    void onReplayRequested();

private:
    void setupOutOfBoundsScenario();
    void startSimulation(float durationSeconds);

    Ui::MainWindow *ui;
    SoccerFieldModel m_fieldModel;
    SoccerFieldWidget* m_fieldWidget;
    QTimer m_simulationTimer;
    float m_timeStepSeconds;
    float m_simulationTimeRemaining;
    float m_maxSimulationDuration;
    bool m_outOfBoundsReported;
};
#endif // MAINWINDOW_H
