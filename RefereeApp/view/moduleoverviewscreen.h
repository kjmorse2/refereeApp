/*
    @Date: 04/20/2026
    @Description: The view class for displaying module selection. Shows module cards
                   with lock and completion visuals. Manages module navigation.
 */

#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVector>
#include "../model/course.h"

class ModuleOverviewScreen : public QWidget {
    Q_OBJECT

public:
    /// \brief Builds module cards and navigation controls.
    explicit ModuleOverviewScreen(Course* course, QWidget *parent = nullptr);
    /// \brief Recomputes lock/complete state visuals based on current progress.
    void refreshModuleStates();

signals:
    /// \brief Emitted when the user chooses a module to start.
    void moduleSelected(int moduleIndex);
    /// \brief Emitted when user requests back navigation.
    void backClicked();

private:
    /// \brief Pointer to the course being displayed.
    Course* course;

    /// \brief Container widgets for each module card.
    QVector<QWidget*> moduleCards;

    /// \brief Badge labels showing module number or completion state.
    QVector<QLabel*> badges;

    /// \brief Title labels for each module.
    QVector<QLabel*> titles;

    /// \brief Description labels for each module.
    QVector<QLabel*> descriptions;

    /// \brief Start buttons for each module.
    QVector<QPushButton*> startButtons;
};
