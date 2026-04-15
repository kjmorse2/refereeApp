#ifndef QUESTIONSCREEN_H
#define QUESTIONSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "../model/topic.h"
#include "soccerfieldwidget.h"

class QuestionScreen : public QWidget
{
    Q_OBJECT
public:
    explicit QuestionScreen(Topic* topic, int topicIndex, QWidget *parent = nullptr);
public slots:
    /// \brief Sequence for showing answer validity and making 'Next' button visible
    /// /param isCorrect - true if the answer chosen was correct, false if not
    void onAnswerValidityChecked(bool isCorrect);
signals:
    /// \brief Emitted when an answer choice is selected.
    /// \param currentQuestionIndex - the index of the current question
    /// \param answerChoiceIndex - the index of the answer choice selected
    void answerChoiceSelected(int currentQuestionIndex, int answerChoiceIndex);

    /// \brief Emitted when all questions for the topic are finished.
    /// \param topicIndex - the index of the topic for these questions
    void questionsFinished(int topicIndex);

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

    /// \brief Helper method for flashing button color and displaying answer validity.
    void flashButton(QPushButton *button, const QString &color, const QString &text);

private slots:
    /// \brief Moves to the next Question.
    void onNextClicked();
};

#endif // QUESTIONSCREEN_H
