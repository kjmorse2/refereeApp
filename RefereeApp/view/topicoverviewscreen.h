#ifndef TOPICOVERVIEWSCREEN_H
#define TOPICOVERVIEWSCREEN_H

#include <QWidget>
#include <QVector>
#include <QLabel>
#include <QPushButton>
#include "../model/topic.h"

class TopicOverviewScreen : public QWidget {
    Q_OBJECT

public:
    /// \brief Builds topic cards for a module and wires selection callbacks.
    explicit TopicOverviewScreen(QVector<Topic*> &topics, QWidget *parent = nullptr);
    /// \brief Refreshes score labels and visual states from each topic's latest progress.
    void refreshScores();

private:
    QVector<Topic*> m_topics;
    QVector<QWidget*> m_cards;
    QVector<QLabel*> m_badges;
    QVector<QLabel*> m_titleLabels;
    QVector<QLabel*> m_scoreLabels;
    QVector<QPushButton*> m_startButtons;

    void applyTopicStyle(int index);

signals:
    /// \brief Emitted when a topic is selected.
    void topicSelected(int topicIndex);
    /// \brief Emitted when user requests back navigation.
    void backClicked();
};

#endif // TOPICOVERVIEWSCREEN_H
