#include "topic.h"
#include <QJsonArray>

double Topic::requiredAccuracy = 80.0;

Topic::Topic(QObject *parent)
    : QObject{parent}, explanation(nullptr), bestAccuracy(0.0)
{}

Topic::Topic(const QJsonObject& json, QObject *parent)
    : QObject{parent}
{
    title = json["title"].toString();
    bestAccuracy = json["score"].toDouble();
    explanation = new Explanation(json["explanations"].toArray(), this);
    
    // Future: Parse questions array here if present
}

bool Topic::passed()
{
    return bestAccuracy >= requiredAccuracy;
}

double Topic::getBestAccuracy() const{
    return bestAccuracy;
}

QString Topic::getTitle() const{
    return title;
}
