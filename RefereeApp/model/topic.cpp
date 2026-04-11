#include "topic.h"
#include <QJsonArray>

Topic::Topic(const QJsonObject& json, QObject *parent)
    : QObject{parent}
{
    title = json["title"].toString();
    explanation = new Explanation(json["explanations"].toArray(), this);
    
    // Future: Parse questions array here if present
}

bool Topic::passed() {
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
