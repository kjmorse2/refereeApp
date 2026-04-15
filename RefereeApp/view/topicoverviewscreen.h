#ifndef TOPICOVERVIEWSCREEN_H
#define TOPICOVERVIEWSCREEN_H

#include <QWidget>
#include <QVector>
#include "../model/topic.h"

class TopicOverviewScreen : public QWidget {
    Q_OBJECT

public:
    explicit TopicOverviewScreen(QVector<Topic*> &topics, QWidget *parent = nullptr);

signals:
    void topicSelected(int topicIndex);
    void backClicked();
};

#endif // TOPICOVERVIEWSCREEN_H
