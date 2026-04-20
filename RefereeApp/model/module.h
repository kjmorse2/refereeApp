#ifndef MODULE_H
#define MODULE_H

#include <QObject>
#include <QString>
#include <vector>
#include <QJsonObject>
#include "topic.h"

using std::vector;

class Module : public QObject
{
    Q_OBJECT
private:
    QString title;
    double score = 0.0;
    vector<Topic*> topics;

public:
    /// \brief Constructs an empty module instance.
    explicit Module(QObject *parent = nullptr);
    
    /// \brief Constructs a Module from a JSON object.
    Module(const QJsonObject& json, QObject *parent = nullptr);

    /// \brief Appends a topic to this module.
    /// \param topic Topic pointer owned by the module after insertion.
    void addTopic(Topic* topic);

    /// \brief Returns the module title.
    QString getTitle() const;

    /// \brief Returns the topic at a given index.
    /// \param index Zero-based topic index.
    /// \return Topic pointer at the requested index.
    Topic* getTopic(int index) const;

    /// \brief Returns all topics contained in the module.
    const vector<Topic*>& getTopics() const;

    /// \brief Returns topic count for this module.
    int getTopicCount() const;

    /// \brief Returns the module score value.
    double getScore() const;

    /// \brief Returns whether all topics in the module are passed.
    bool isCompleted() const;

    /// \brief Returns whether the topic at index is currently unlocked.
    /// \param topicIndex Zero-based topic index.
    bool isTopicUnlocked(int topicIndex) const;

    /// \brief Returns whether the topic at index is completed.
    /// \param topicIndex Zero-based topic index.
    bool isTopicCompleted(int topicIndex) const;
};

#endif // MODULE_H
