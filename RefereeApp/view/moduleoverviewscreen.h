#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVector>
#include "../model/course.h"

class ModuleOverviewScreen : public QWidget {
    Q_OBJECT

public:
    explicit ModuleOverviewScreen(Course* course, QWidget *parent = nullptr);
    void refreshModuleStates();

signals:
    void moduleSelected(int moduleIndex);
    void backClicked();

private:
    Course* m_course;
    QVector<QWidget*> m_moduleCards;
    QVector<QLabel*> m_badges;
    QVector<QLabel*> m_titles;
    QVector<QLabel*> m_descriptions;
    QVector<QPushButton*> m_startButtons;
};
