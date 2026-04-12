#include "mainwindow.h"
#include "startscreen.h"
#include "moduleoverviewscreen.h"
#include "topicoverviewscreen.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      m_course(new Course(":/course.json", this))
{
    setWindowTitle("Soccer Referee Training");
    setMinimumSize(700, 500);
    resize(800, 600);

    m_stack = new QStackedWidget(this);
    setCentralWidget(m_stack);

    m_startScreen = new StartScreen(this);
    m_moduleOverview = new ModuleOverviewScreen(m_course, this);

    m_stack->addWidget(m_startScreen);
    m_stack->addWidget(m_moduleOverview);

    // Build a TopicOverviewScreen for each module from Course data
    for (int i = 0; i < m_course->getModuleCount(); ++i) {
        Module* mod = m_course->getModule(i);
        const auto& topics = mod->getTopics();
        QVector<Topic*> topicVec(topics.begin(), topics.end());
        auto *topicScreen = new TopicOverviewScreen(topicVec, this);
        m_topicOverviews.append(topicScreen);
        m_stack->addWidget(topicScreen);
        connect(topicScreen, &TopicOverviewScreen::topicSelected, this, &MainWindow::onTopicSelected);
    }

    m_stack->setCurrentWidget(m_startScreen);

    connect(m_startScreen, &StartScreen::startClicked, this, &MainWindow::showModuleOverview);
    connect(m_moduleOverview, &ModuleOverviewScreen::moduleSelected, this, &MainWindow::onModuleSelected);
}

void MainWindow::showModuleOverview() {
    m_stack->setCurrentWidget(m_moduleOverview);
}

void MainWindow::onModuleSelected(int moduleIndex) {
    if (moduleIndex >= 0 && moduleIndex < m_topicOverviews.size()) {
        m_stack->setCurrentWidget(m_topicOverviews[moduleIndex]);
    }
}

void MainWindow::onTopicSelected(int topicIndex) {
    //TODO: do this in next sprint
}

