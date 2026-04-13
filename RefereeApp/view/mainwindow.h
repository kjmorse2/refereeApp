#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "../model/course.h"

class StartScreen;
class ModuleOverviewScreen;
class TopicOverviewScreen;
class ExplanationScreen;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void showModuleOverview();
    void onModuleSelected(int moduleIndex);
    void onTopicSelected(int topicIndex);
    void onExplanationsFinished();

private:
    QStackedWidget *m_stack;
    StartScreen *m_startScreen;
    ModuleOverviewScreen *m_moduleOverview;
    QVector<TopicOverviewScreen*> m_topicOverviews;
    QVector<ExplanationScreen*> m_explanationScreens;
    int m_currentModuleIndex;

    Course *m_course;
};
