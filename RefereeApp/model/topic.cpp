#include "topic.h"

Topic::Topic(QObject *parent)
    : QObject{parent}{}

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
