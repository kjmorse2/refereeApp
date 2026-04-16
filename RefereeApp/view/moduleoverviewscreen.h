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
    Course* m_course;
    QVector<QWidget*> m_moduleCards;
    QVector<QLabel*> m_badges;
    QVector<QLabel*> m_titles;
    QVector<QLabel*> m_descriptions;
    QVector<QPushButton*> m_startButtons;
};
