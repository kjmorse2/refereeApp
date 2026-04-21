#include "question.h"
#include <QString>
#include <vector>

using std::vector;

Question::Question(QObject *parent) : QObject(parent), correctAnswer(0)
{
}

Question::Question(QString questionString, QObject *parent):
    QObject{parent},
    questionString(questionString),
    correctAnswer(0)
{
}

QString Question::getQuestionText()
{
    return questionString;
}

void Question::addAnswerChoice(QString answerChoice)
{
    answerChoices.push_back(answerChoice);
}

QString Question::getAnswerChoice(int index)
{
    if(index >= 0 && (size_t)index < answerChoices.size())
        return answerChoices.at(index);

    // Return empty string if index is out of bounds
    return "";
}

void Question::setCorrectAnswer(int correctIndex)
{
    if(correctIndex >= 0 && (size_t)correctIndex < answerChoices.size())
        correctAnswer = correctIndex;
}

bool Question::isCorrect(int index)
{
    return index == correctAnswer;
}

void Question::setVisualScenePath(const QString& visualScenePath)
{
    this->visualScenePath = visualScenePath;
}

QString Question::getVisualScenePath() const
{
    return visualScenePath;
}
