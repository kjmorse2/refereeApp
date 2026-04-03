#ifndef TOPIC_H
#define TOPIC_H

#include <QObject>

class Topic : public QObject
{
    Q_OBJECT
public:
    explicit Topic(QObject *parent = nullptr);

signals:
};

#endif // TOPIC_H
