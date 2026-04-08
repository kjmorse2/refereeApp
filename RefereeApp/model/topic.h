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
    Explanation explanation;

    vector<Question> questions;

    double bestAccuracy;

    static double requiredAccuracy;

public:
    explicit Topic(QObject *parent = nullptr);

    /// \brief returns if the user has passed this topic.
    /// \return boolean representing if the user has passed the topic.
    bool passed();

signals:
};

#endif // TOPIC_H
