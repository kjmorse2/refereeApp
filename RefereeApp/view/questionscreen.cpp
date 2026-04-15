#include "questionscreen.h"

QuestionScreen::QuestionScreen(Topic* topic, int topicIndex, QWidget *parent)
    : QWidget{parent}
{
    // TODO: build layout

    connect(m_callOnTeam1, &QPushButton::clicked, this, [this]() {
        emit answerChoiceSelected(m_currentQuestionIndex, 0);
    });
    connect(m_callOnTeam2, &QPushButton::clicked, this, [this]() {
        emit answerChoiceSelected(m_currentQuestionIndex, 1);
    });

    connect(this, &QuestionScreen::answerChoiceSelected, m_topic, &Topic::checkAnswerChoice);
    connect(m_topic, &Topic::answerValidityChecked, this, &QuestionScreen::onAnswerValidityChecked);
}

void QuestionScreen::onAnswerValidityChecked(bool isCorrect)
{
    if (isCorrect)
    {
        if (m_answerChoiceIndex == 0)
        {
            // TODO: code to change Team 1 button color to green, text to white saying 'Correct', for 1.5 secs
            // then back to normal colors
        }
        else
        {
            // TODO: code to change Team 2 button color to green, text to white saying 'Correct', for 1.5 secs
            // then back to normal colors
        }
    }
    else
    {
        if (m_answerChoiceIndex == 0)
        {
            // TODO: code to change Team 1 button color to red, text to white saying 'Incorrect', for 1.5 secs
            // then back to normal colors
        }
        else
        {
            // TODO: code to change Team 2 button color to red, text to white saying 'Incorrect', for 1.5 secs
            // then back to normal colors
        }
    }

    m_nextButton->setVisible(true);
}

void QuestionScreen::onNextClicked()
{
    m_currentQuestionIndex++;
    if (m_currentQuestionIndex >= m_topic->getQuestionCount())
    {
        emit questionsFinished(m_topicIndex);
    }
    else
    {
        m_nextButton->setVisible(false);
        m_questionTextLabel->setText(m_topic->getQuestion(m_currentQuestionIndex)->getQuestionText());
        m_callOnTeam1->setText(m_topic->getQuestion(m_currentQuestionIndex)->getAnswerChoice(0));
        m_callOnTeam2->setText(m_topic->getQuestion(m_currentQuestionIndex)->getAnswerChoice(1));
    }
}
