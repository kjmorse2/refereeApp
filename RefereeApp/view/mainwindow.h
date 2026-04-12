#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "../model/course.h"

class StartScreen;
class ModuleOverviewScreen;
class TopicOverviewScreen;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void showModuleOverview();
    void onModuleSelected(int moduleIndex);
    void onTopicSelected(int topicIndex);

private:
    QStackedWidget *m_stack;
    StartScreen *m_startScreen;
    ModuleOverviewScreen *m_moduleOverview;
    QVector<TopicOverviewScreen*> m_topicOverviews;

    Course *m_course;
};
