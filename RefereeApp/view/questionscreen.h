#ifndef QUESTIONSCREEN_H
#define QUESTIONSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include "../model/topic.h"
#include "../../SoccerFieldLib/soccerfieldwidget.h"

class QuestionScreen : public QWidget
{
    Q_OBJECT
public:
    /// \brief Constructs the question screen for a specific topic.
    explicit QuestionScreen(Topic* topic, int topicIndex, QWidget *parent = nullptr);
    /// \brief Resets state so question flow restarts from question zero.
    void resetForTopicStart();
public slots:
    /// \brief Sequence for showing answer validity and making 'Next' button visible
    /// /param isCorrect - true if the answer chosen was correct, false if not
    void onAnswerValidityChecked(bool isCorrect);
signals:
    /// \brief Emitted when an answer choice is selected.
    /// \param currentQuestionIndex - the index of the current question
    /// \param answerChoiceIndex - the index of the answer choice selected
    void answerChoiceSelected(int currentQuestionIndex, int answerChoiceIndex);

    /// \brief Emitted when a new topic run should randomize question order.
    void questionShuffleRequested();

    /// \brief Emitted when all questions for the topic are finished.
    /// \param topicIndex - the index of the topic for these questions
    void questionsFinished(int topicIndex);

    /// \brief Emitted when the current run score should be committed to the Topic model.
    /// \param correctAnswerCount - number of correct answers in this run
    void topicScoreUpdateRequested(int correctAnswerCount);

    /// \brief Emitted when user taps Back.
    void backRequested();

private:
    /// \brief Pointer to a Topic for read-only.
    Topic* m_topic;

    /// \brief The index of the Topic.
    int m_topicIndex;

    /// \brief The text of the question itself.
    QLabel* m_questionTextLabel;

    /// \brief Widget to display soccer plays.
    SoccerFieldWidget* m_soccerField;

    /// \brief Buttons to select which team to make the call on.
    QPushButton* m_callOnTeam1;
    QPushButton* m_callOnTeam2;

    /// \brief Moves to the next question.
    QPushButton* m_nextButton;

    /// \brief The index of the answer choice selected,
    ///        0 for Team 1 button, 1 for Team 2 button.
    int m_answerChoiceIndex;

    /// \brief The index of the question being shown.
    int m_currentQuestionIndex;

    /// \brief Count of correct answers for the current topic run.
    int m_correctAnswerCount;

    /// \brief True after the current question has been answered once.
    bool m_hasAnsweredCurrentQuestion;

    /// \brief Helper method for flashing button color and displaying answer validity.
    void flashButton(QPushButton *button, const QString &color, const QString &text);

    /// \brief Loads and starts playback for the current question visual scene.
    void loadCurrentQuestionScene();

    /// \brief Starts stepping the loaded scene simulation.
    void startScenePlayback();

    /// \brief Steps simulation and redraws field.
    void onSimulationStep();

    /// \brief Reloads current scene and replays from start.
    void onReplayRequested();

    /// \brief Timer driving simulation playback.
    QTimer m_simulationTimer;

    /// \brief Remaining playback budget in seconds.
    float m_simulationTimeRemainingSeconds;

    /// \brief Raw bytes for currently loaded scene, used for replay reset.
    QByteArray m_currentSceneBytes;

private slots:
    /// \brief Moves to the next Question.
    void onNextClicked();
};

#endif // QUESTIONSCREEN_H
