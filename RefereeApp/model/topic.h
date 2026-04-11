#ifndef TOPIC_H
#define TOPIC_H

#include <QObject>
#include <vector>
#include "explanation.h"
#include "question.h"

class Topic : public QObject
{
    Q_OBJECT

private:
    // member variables
    Explanation explanation; // TODO: should this be a list?
    vector<Question> questions; // list of questions contained for the topic
    bool topicPassed = false; // indicates if the user has passed the topic
    int score; // score for the topic
    const double requiredScore = .8; // score percentage needed to pass a topic

    // methods


public:
    explicit Topic(QObject *parent = nullptr);

    /// \brief returns if the user has passed this topic.
    /// \return boolean representing if the user has passed the topic.
    bool passed();

signals:
    /// \brief returns if the user has passed this topic.
    void userPassedTopic(Topic* topic);

public slots:
    /// \brief returns if the user has passed this topic.
    /// \param score to update the topic to.
    void updateScore(int score);
};

#endif // TOPIC_H
