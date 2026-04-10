#include "mainwindow.h"
#include "startscreen.h"
#include "moduleoverviewscreen.h"
#include "topicoverviewscreen.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Soccer Referee Training");
    setMinimumSize(700, 500);
    resize(800, 600);

    buildModuleData();
    buildTopicData();

    m_stack = new QStackedWidget(this);
    setCentralWidget(m_stack);

    m_startScreen = new StartScreen(this);
    m_moduleOverview = new ModuleOverviewScreen(m_modules, this);
    m_topic1Overview = new TopicOverviewScreen(m_topics1, this);
    m_topic2Overview = new TopicOverviewScreen(m_topics2, this);
    m_topic3Overview = new TopicOverviewScreen(m_topics3, this);

    m_stack->addWidget(m_startScreen);
    m_stack->addWidget(m_moduleOverview);
    m_stack->addWidget(m_topic1Overview);
    m_stack->addWidget(m_topic2Overview);
    m_stack->addWidget(m_topic3Overview);


    m_stack->setCurrentWidget(m_startScreen);

    connect(m_startScreen, &StartScreen::startClicked, this, &MainWindow::showModuleOverview);
    connect(m_moduleOverview, &ModuleOverviewScreen::moduleSelected, this, &MainWindow::onModuleSelected);
    connect(m_topic1Overview, &TopicOverviewScreen::topicSelected, this, &MainWindow::onTopicSelected);
    connect(m_topic2Overview, &TopicOverviewScreen::topicSelected, this, &MainWindow::onTopicSelected);
    connect(m_topic3Overview, &TopicOverviewScreen::topicSelected, this, &MainWindow::onTopicSelected);
}

void MainWindow::buildModuleData() {
    Module* m1 = new Module();
    Module* m2 = new Module();
    Module* m3 = new Module();


    m_modules = { m1, m2, m3 };
}

void MainWindow::buildTopicData() {
    Topic* t1 = new Topic();
    Topic* t2 = new Topic();
    Topic* t3 = new Topic();
    m_topics1 = { t1, t2, t3 };

    Topic* t4 = new Topic();
    Topic* t5 = new Topic();
    Topic* t6 = new Topic();
    m_topics2 = { t4, t5, t6 };

    Topic* t7 = new Topic();
    Topic* t8 = new Topic();
    Topic* t9 = new Topic();
    m_topics3 = { t7, t8, t9 };
}

void MainWindow::showModuleOverview() {
    m_stack->setCurrentWidget(m_moduleOverview);
}

void MainWindow::onModuleSelected(int moduleIndex) {
    switch(moduleIndex){
    case 0:
        m_stack->setCurrentWidget(m_topic1Overview);
        break;
    case 1:
        m_stack->setCurrentWidget(m_topic2Overview);
        break;
    case 2:
        m_stack->setCurrentWidget(m_topic3Overview);
        break;
    }
}

void MainWindow::onTopicSelected(int topicIndex) {
    //TODO: do this in next sprint
}

