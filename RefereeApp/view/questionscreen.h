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
    explicit QuestionScreen(Topic* topic, QWidget *parent = nullptr);
public slots:
    /// \brief Sequence for showing answer validity and moving to the next question.
    /// /param isCorrect - true if the answer chosen was correct, false if not
    /// \param answerChoiceIndex - the index of the answer choice selected
    void onAnswerValidityChecked(bool isCorrect, int answerChoiceIndex);
signals:
    /// \brief Emitted when an answer choice is selected.
    /// \param currentQuestionIndex - the index of the current question
    /// \param answerChoiceIndex - the index of the answer choice selected
    void answerChoiceSelected(int currentQuestionIndex, int answerChoiceIndex);

private:
    /// \brief Pointer to a Topic for read-only.
    Topic* m_topic;

    /// \brief The text of the question itself.
    QLabel m_questionText;

    /// \brief Widget to display soccer plays.
    SoccerFieldWidget m_soccerField;

    /// \brief Buttons to select which team to make the call on.
    QPushButton m_callOnTeam1;
    QPushButton m_callOnTeam2;

    /// \brief The index of the question being shown.
    int m_currentQuestion;
};

#endif // QUESTIONSCREEN_H
