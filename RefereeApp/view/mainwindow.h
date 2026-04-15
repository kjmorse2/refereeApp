#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include "../model/course.h"

class StartScreen;
class ModuleOverviewScreen;
class TopicOverviewScreen;
class ExplanationScreen;
class QuestionScreen;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void showModuleOverview();
    void onModuleSelected(int moduleIndex);
    void onTopicSelected(int topicIndex);
    void onExplanationsFinished(int topicIndex);
    void onQuestionsFinished(int topicIndex);
    void onBackToStart();
    void onBackToModuleOverview();
    void onBackToTopicOverview();

private:
    QStackedWidget *m_stack;
    StartScreen *m_startScreen;
    ModuleOverviewScreen *m_moduleOverview;
    QVector<TopicOverviewScreen*> m_topicOverviews;
    QVector<ExplanationScreen*> m_explanationScreens;
    QVector<QuestionScreen*> m_questionScreens;
    int m_currentModuleIndex;

    Course *m_course;
};
