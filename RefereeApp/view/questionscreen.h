/*
    @Date: 04/20/2026
    @Description: The view class for displaying quiz questions. Renders questions with
                   visual scenes and answer buttons. Manages question navigation, scoring,
                   and emits signals for topic completion.
 */

#ifndef QUESTIONSCREEN_H
#define QUESTIONSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QFrame>
#include "../model/topic.h"
#include "../../SoccerFieldLib/soccerfieldwidget.h"

class QuestionScreen : public QWidget
{
    Q_OBJECT
public:
    /// \brief Constructs the question screen for a specific topic.
    /// \param topic - pointer to the topic containing questions
    /// \param topicIndex - index of the topic being displayed
    /// \param parent - parent widget
    explicit QuestionScreen(Topic* topic, int topicIndex, QWidget *parent = nullptr);

    /// \brief Resets state so question flow restarts from question zero.
    void resetForTopicStart();

public slots:
    /// \brief Handles answer validity check and displays feedback.
    /// \param isCorrect - true if the answer chosen was correct, false otherwise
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
    /// \brief Pointer to the topic being displayed (read-only).
    Topic* topic;

    /// \brief Index of the topic in its parent module.
    int topicIndex;

    /// \brief Label widget displaying the question text.
    QLabel* questionTextLabel;

    /// \brief Progress label showing the current quiz position.
    QLabel* progressLabel;

    /// \brief Widget displaying soccer field visual scenes.
    SoccerFieldWidget* soccerField;

    /// \brief Card containing the soccer field visual.
    QFrame* fieldCard;

    /// \brief Buttons for selecting Team 1 or Team 2 answer choice.
    QPushButton* optionButton1;
    QPushButton* optionButton2;

    /// \brief Button for advancing to the next question.
    QPushButton* nextButton;

    /// \brief Index of the selected answer choice (0 for Team 1, 1 for Team 2).
    int answerChoiceIndex;

    /// \brief Index of the current question being displayed.
    int currentQuestionIndex;

    /// \brief Count of correct answers in the current topic run.
    int correctAnswerCount;

    /// \brief Flag indicating if the current question has been answered.
    bool hasAnsweredCurrentQuestion;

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

    /// \brief Refreshes question text, answers, and progress label.
    void updateQuestionContent();

    /// \brief Timer controlling scene simulation playback.
    QTimer simulationTimer;

    /// \brief Remaining time budget for current scene simulation in seconds.
    float simulationTimeRemainingSeconds;

    /// \brief Raw JSON bytes for the currently loaded scene (for replay reset).
    QByteArray currentSceneBytes;

private slots:
    /// \brief Moves to the next Question.
    void onNextClicked();
};

#endif // QUESTIONSCREEN_H
