/*
    @Date: 04/20/2026
    @Description: The model class for a module, which contains multiple topics.
                   Manages module state including topic collection, completion status,
                   and topic unlock logic based on previous topic scores.
 */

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
    /// \brief The title of this module.
    QString title;

    /// \brief Overall module score value.
    double score = 0.0;

    /// \brief Collection of topics belonging to this module.
    vector<Topic*> topics;

public:
    /// \brief Constructs an empty module instance.
    explicit Module(QObject *parent = nullptr);
    
    /// \brief Constructs a Module from a JSON object.
    /// \param json - the JSON object containing module data
    Module(const QJsonObject& json, QObject *parent = nullptr);

    /// \brief Appends a topic to this module.
    /// \param topic - pointer owned by the module after insertion
    void addTopic(Topic* topic);

    /// \brief Returns the module title.
    /// \return the title of this module as a string
    QString getTitle() const;

    /// \brief Returns the topic at a given index.
    /// \param index - zero-based topic index
    /// \return topic pointer at the requested index
    Topic* getTopic(int index) const;

    /// \brief Returns all topics contained in the module.
    /// \return a const reference to the vector of all Topic pointers
    const vector<Topic*>& getTopics() const;

    /// \brief Returns the number of topics in this module.
    /// \return the count of topics contained in this module
    int getTopicCount() const;

    /// \brief Returns the module score value.
    /// \return the overall score for this module
    double getScore() const;

    /// \brief Returns whether all topics in the module are passed.
    /// \return true if all topics are completed, false otherwise
    bool isCompleted() const;

    /// \brief Returns whether the topic at index is currently unlocked.
    /// \param topicIndex - zero-based topic index
    /// \return true if the topic is unlocked, false if locked
    bool isTopicUnlocked(int topicIndex) const;

    /// \brief Returns whether the topic at index is completed.
    /// \param topicIndex - zero-based topic index
    /// \return true if the topic is completed, false otherwise
    bool isTopicCompleted(int topicIndex) const;
};

#endif // MODULE_H
