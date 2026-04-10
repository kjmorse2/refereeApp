#include "module.h"
#include <QJsonArray>

Module::Module(QObject *parent)
    : QObject{parent}, score(0.0)
{}

Module::Module(const QJsonObject& json, QObject *parent)
    : QObject{parent}
{
    title = json["title"].toString();
    score = json["score"].toDouble();

    QJsonArray topicsArray = json["topics"].toArray();
    for (int i = 0; i < topicsArray.size(); ++i) {
        addTopic(new Topic(topicsArray[i].toObject(), this));
    }
}

void Module::addTopic(Topic* topic)
{
    topic->setParent(this);
    topics.push_back(topic);
}

QString Module::getTitle(){
    return title;
}

double Module::getScore(){
    return score;
}
