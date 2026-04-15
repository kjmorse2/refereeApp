#pragma once
#include <QWidget>
#include "../model/course.h"

class ModuleOverviewScreen : public QWidget {
    Q_OBJECT

public:
    explicit ModuleOverviewScreen(Course* course, QWidget *parent = nullptr);

signals:
    void moduleSelected(int moduleIndex);
    void backClicked();

private:
    Course* m_course;
};
