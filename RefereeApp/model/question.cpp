#include "question.h"
#include <string>
#include <vector>

using std::string;
using std::vector;

Question::Question(string questionString):
    questionString(questionString),
    correctAnswer(0)
{
}

void Question::addAnswerChoice(string answerString)
{
    answerChoices.push_back(answerString);
}

void Question::setCorrectAnswer(int correctIndex)
{
    correctAnswer = correctIndex;
}

bool Question::isCorrect(int index)
{
    return index == correctAnswer;
}

string Question::getAnswerChoice(int index)
{
    return answerChoices.at(index);
}
