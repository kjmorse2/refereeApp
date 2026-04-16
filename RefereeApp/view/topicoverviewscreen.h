#ifndef TOPICOVERVIEWSCREEN_H
#define TOPICOVERVIEWSCREEN_H

#include <QWidget>
#include <QVector>
#include <QLabel>
#include "../model/topic.h"

class TopicOverviewScreen : public QWidget {
    Q_OBJECT

public:
    explicit TopicOverviewScreen(QVector<Topic*> &topics, QWidget *parent = nullptr);
    void refreshScores();

private:
    QVector<Topic*> m_topics;
    QVector<QLabel*> m_scoreLabels;

signals:
    void topicSelected(int topicIndex);
    void backClicked();
};

#endif // TOPICOVERVIEWSCREEN_H
