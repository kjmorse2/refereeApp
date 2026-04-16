#ifndef EXPLANATIONSCREEN_H
#define EXPLANATIONSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include "../model/topic.h"
#include "../../SoccerFieldLib/soccerfieldwidget.h"

class ExplanationScreen : public QWidget
{
    Q_OBJECT

public:
    explicit ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent = nullptr);
    void resetForTopicStart();

signals:
    void explanationsFinished(int topicIndex);
    void backRequested();

private slots:
    void onNextClicked();
    void onSimulationStep();
    void onReplayRequested();

private:
    Topic* m_topic;
    int m_topicIndex;
    int m_currentSlideIndex;
    QLabel* m_textLabel;
    SoccerFieldWidget* m_soccerField;
    QPushButton* m_nextButton;

    QTimer m_simulationTimer;
    float m_simulationTimeRemainingSeconds;
    QByteArray m_currentSceneBytes;

    void loadCurrentExplanationScene();
    void startScenePlayback();
};

#endif // EXPLANATIONSCREEN_H
