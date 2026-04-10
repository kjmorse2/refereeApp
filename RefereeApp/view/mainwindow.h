#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QVector>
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
    QVector<Module*> m_modules;

    TopicOverviewScreen *m_topic1Overview;
    TopicOverviewScreen *m_topic2Overview;
    TopicOverviewScreen *m_topic3Overview;
    QVector<Topic*> m_topics1;
    QVector<Topic*> m_topics2;
    QVector<Topic*> m_topics3;

    void buildModuleData();
    void buildTopicData();
};
