/*
    @Date: 04/20/2026
    @Description: The view class for displaying topic selection within a module.
                   Shows topic cards with lock and completion visuals. Emits signals
                   when topics are selected.
 */

#ifndef TOPICOVERVIEWSCREEN_H
#define TOPICOVERVIEWSCREEN_H

#include <QWidget>
#include <QVector>
#include <QLabel>
#include <QPushButton>
#include "../model/module.h"

class TopicOverviewScreen : public QWidget {
    Q_OBJECT

public:
    /// \brief Builds topic cards for a module and wires selection callbacks.
    explicit TopicOverviewScreen(Module* module, QWidget *parent = nullptr);
    /// \brief Refreshes score labels and visual states from each topic's latest progress.
    void refreshScores();

private:
    /// \brief Pointer to the module being displayed.
    Module* module;

    /// \brief Container widgets for each topic card.
    QVector<QWidget*> cards;

    /// \brief Badge labels showing topic number or lock/completion state.
    QVector<QLabel*> badges;

    /// \brief Score labels showing percentage for each topic.
    QVector<QLabel*> scoreLabels;

    /// \brief Start buttons for each topic.
    QVector<QPushButton*> startButtons;

    /// \brief Applies visual styling to a topic card based on its state.
    /// \param index - the topic index to apply styling to
    void applyTopicStyle(int index);

signals:
    /// \brief Emitted when a topic is selected.
    void topicSelected(int topicIndex);
    /// \brief Emitted when user requests back navigation.
    void backClicked();
};

#endif // TOPICOVERVIEWSCREEN_H
