#include "module.h"
#include <QJsonArray>

Module::Module(QObject *parent)
    : QObject{parent}
{}

Module::Module(const QJsonObject& json, QObject *parent)
    : QObject{parent}
{
    title = json["title"].toString();

    QJsonArray topicsArray = json["topics"].toArray();
    for (int i = 0; i < topicsArray.size(); ++i)
    {
        addTopic(new Topic(topicsArray[i].toObject(), this));
    }
}

void Module::addTopic(Topic* topic)
{
    topic->setParent(this);
    topics.push_back(topic);
}

QString Module::getTitle() const
{
    return title;
}

Topic* Module::getTopic(int index) const
{
    Q_ASSERT(index >= 0 && index < static_cast<int>(topics.size()));
    return topics[index];
}

const vector<Topic*>& Module::getTopics() const
{
    return topics;
}

int Module::getTopicCount() const
{
    return static_cast<int>(topics.size());
}

double Module::getScore() const
{
    return score;
}

bool Module::isCompleted() const
{
    if (topics.empty())
        return false;
    for (const Topic* t : topics)
    {
        if (!t->passed())
            return false;
    }
    return true;
}

bool Module::isTopicUnlocked(int topicIndex) const
{
    if (topicIndex < 0 || topicIndex >= static_cast<int>(topics.size()))
    {
        return false;
    }

    // The first topic is always available when entering a module.
    if (topicIndex == 0)
    {
        return true;
    }

    Topic* previousTopic = topics[topicIndex - 1];
    return previousTopic != nullptr && previousTopic->passed();
}

bool Module::isTopicCompleted(int topicIndex) const
{
    if (topicIndex < 0 || topicIndex >= static_cast<int>(topics.size()))
    {
        return false;
    }

    Topic* topic = topics[topicIndex];
    return topic != nullptr && topic->passed();
}
