#ifndef TOPIC_H
#define TOPIC_H

#include <QObject>
#include <vector>
#include <QString>
#include <QJsonObject>
#include "explanation.h"
#include "question.h"

using std::vector;

class Topic : public QObject
{
    Q_OBJECT

private:
    QString title;
    Explanation* explanation;

    vector<Question> questions;

    double bestAccuracy;

    static double requiredAccuracy;

public:
    explicit Topic(QObject *parent = nullptr);
    
    /// \brief Constructs a Topic from a JSON object.
    Topic(const QJsonObject& json, QObject *parent = nullptr);

    /// \brief returns if the user has passed this topic.
    /// \return boolean representing if the user has passed the topic.
    bool passed();

    /// \brief returns the user's best score.
    /// \return returns the best score in double format.
    double getBestAccuracy() const;

    /// \brief returns the title of this topic.
    /// \return returns the title as a QString.
    QString getTitle() const;

signals:
};

#endif // TOPIC_H
