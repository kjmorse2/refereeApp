#include "question.h"
#include <string>
#include <vector>

using std::string;
using std::vector;

Question::Question(QObject *parent) : QObject(parent), correctAnswer(0)
{
}

Question::Question(string questionString):
    questionString(questionString),
    correctAnswer(0)
{
}

void Question::addAnswerChoice(string answerString)
{
    answerChoices.push_back(answerString);
}

void Question::removeAnswerChoice(int index)
{
    if(index >= 0 && (size_t)index < answerChoices.size() && answerChoices.size() > 0)
        answerChoices.erase(answerChoices.begin() + index);
}

void Question::modifyAnswerChoice(int index, string newAnswerChoice)
{
    if(index >= 0 && (size_t)index < answerChoices.size())
        answerChoices[index] = newAnswerChoice;
}

string Question::getAnswerChoice(int index)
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
