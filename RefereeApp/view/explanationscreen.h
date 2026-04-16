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
    /// \brief Constructs the explanation screen for a specific topic.
    explicit ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent = nullptr);
    /// \brief Resets state so the topic can be replayed from the first slide.
    void resetForTopicStart();

signals:
    /// \brief Emitted after the final explanation slide.
    void explanationsFinished(int topicIndex);
    /// \brief Emitted when user taps Back.
    void backRequested();

private slots:
    /// \brief Moves to the next explanation slide.
    void onNextClicked();
    /// \brief Advances simulation for the currently loaded explanation scene.
    void onSimulationStep();
    /// \brief Replays the current explanation visual scene from initial state.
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

    /// \brief Loads the explanation scene referenced by the current slide.
    void loadCurrentExplanationScene();
    /// \brief Starts timer-driven playback for the loaded scene.
    void startScenePlayback();
};

#endif // EXPLANATIONSCREEN_H
