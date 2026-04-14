#include "topic.h"
#include <QJsonArray>

Topic::Topic(QObject *parent)
    : QObject{parent}, explanation(nullptr), score(0)
{}

Topic::Topic(const QJsonObject& json, QObject *parent)
    : QObject{parent}, score(0)
{
    title = json["title"].toString();
    explanation = new Explanation(json["explanations"].toArray(), this);
    
    // Future: Parse questions array here if present
}

bool Topic::passed() const {
    return this->topicPassed;
}

void Topic::updateScore(int score) {
    this->score = qBound(0, score, 10);
    // get a score for the topic so we can see if the user passed or not
    double percentage = static_cast<double>(this->score) / static_cast<double>(this->questions.size());
    if(percentage >= this->requiredScore)
        this->topicPassed = true;
    emit userPassedTopic(this);
}

QString Topic::getTitle() const{
    return title;
}

double Topic::getBestAccuracy() const{
    if (questions.empty())
        return 0.0;
    return static_cast<double>(score) / static_cast<double>(questions.size());
}

Explanation* Topic::getExplanation() const
{
    return explanation;
}

Question* Topic::getQuestion(int index) const
{
    return questions[index];
}

int Topic::getQuestionCount() const
{
    return static_cast<int>(questions.size());
}

void Topic::checkAnswerChoice(int currentQuestionIndex, int answerChoiceIndex)
{
    emit answerValidityChecked(questions[currentQuestionIndex]->isCorrect(answerChoiceIndex));
}
