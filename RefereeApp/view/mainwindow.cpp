#include "mainwindow.h"
#include "startscreen.h"
#include "moduleoverviewscreen.h"
#include "topicoverviewscreen.h"
#include "explanationscreen.h"
#include "questionscreen.h"
#include <QFileDialog>
#include <QMessageBox>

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
        auto *topicScreen = new TopicOverviewScreen(mod, this);
        m_topicOverviews.append(topicScreen);
        m_stack->addWidget(topicScreen);
        connect(topicScreen, &TopicOverviewScreen::topicSelected, this, &MainWindow::onTopicSelected);
    }

    for (int moduleIndex = 0; moduleIndex < m_course->getModuleCount(); moduleIndex++)
    {
        Module* mod = m_course->getModule(moduleIndex);
        TopicOverviewScreen* topicOverview = m_topicOverviews[moduleIndex];
        for (int topicIndex = 0; topicIndex < mod->getTopicCount(); topicIndex++)
        {
            Topic* topic = mod->getTopic(topicIndex);

            // Keep overview lock states reactive when a topic is newly passed.
            connect(topic, &Topic::userPassedTopic, topicOverview, &TopicOverviewScreen::refreshScores);
            connect(topic, &Topic::userPassedTopic, m_moduleOverview, &ModuleOverviewScreen::refreshModuleStates);

            auto *explanationScreen = new ExplanationScreen(topic, topicIndex, this);
            m_explanationScreens.append(explanationScreen);
            m_stack->addWidget(explanationScreen);
            connect(explanationScreen, &ExplanationScreen::explanationsFinished, this, &MainWindow::onExplanationsFinished);
            connect(explanationScreen, &ExplanationScreen::backRequested, this, &MainWindow::onBackToTopicOverview);

            auto *questionScreen = new QuestionScreen(topic, topicIndex, this);
            m_questionScreens.append(questionScreen);
            m_stack->addWidget(questionScreen);
            connect(questionScreen, &QuestionScreen::questionsFinished, this, &MainWindow::onQuestionsFinished);
            connect(questionScreen, &QuestionScreen::backRequested, this, &MainWindow::onBackToTopicOverview);
        }
    }

    m_stack->setCurrentWidget(m_startScreen);

    connect(m_startScreen, &StartScreen::startClicked, this, &MainWindow::showModuleOverview);
    connect(m_startScreen, &StartScreen::saveClicked,this, &MainWindow::saveProgress);
    connect(m_startScreen, &StartScreen::loadClicked,this, &MainWindow::loadProgress);
    connect(m_moduleOverview, &ModuleOverviewScreen::moduleSelected, this, &MainWindow::onModuleSelected);

    // Back from module overview to start screen
    connect(m_moduleOverview, &ModuleOverviewScreen::backClicked,
            this, &MainWindow::onBackToStart);

    // Back from each topic overview to module overview
    for (auto *topicScreen : m_topicOverviews) {
        connect(topicScreen, &TopicOverviewScreen::backClicked,
                this, &MainWindow::onBackToModuleOverview);
    }
}

void MainWindow::showModuleOverview() {
    m_moduleOverview->refreshModuleStates();
    m_stack->setCurrentWidget(m_moduleOverview);
}

void MainWindow::onModuleSelected(int moduleIndex) {
    m_currentModuleIndex = moduleIndex;
    if (moduleIndex >= 0 && moduleIndex < m_topicOverviews.size()) {
        m_topicOverviews[moduleIndex]->refreshScores();
        m_stack->setCurrentWidget(m_topicOverviews[moduleIndex]);
    }
}

void MainWindow::onTopicSelected(int topicIndex) {
    int offset = 0;
    for (int i = 0; i < m_currentModuleIndex; i++)
    {
        offset += m_course->getModule(i)->getTopics().size();
    }
    m_explanationScreens[offset + topicIndex]->resetForTopicStart();
    m_stack->setCurrentWidget(m_explanationScreens[offset + topicIndex]);
}

void MainWindow::onExplanationsFinished(int topicIndex)
{
    int offset = 0;
    for (int i = 0; i < m_currentModuleIndex; i++)
    {
        offset += m_course->getModule(i)->getTopics().size();
    }
    m_questionScreens[offset + topicIndex]->resetForTopicStart();
    m_stack->setCurrentWidget(m_questionScreens[offset + topicIndex]);
}

void MainWindow::onQuestionsFinished(int topicIndex)
{
    Q_UNUSED(topicIndex);
    onBackToTopicOverview();
}

void MainWindow::onBackToStart() {
    m_stack->setCurrentWidget(m_startScreen);
}

void MainWindow::onBackToModuleOverview() {
    m_moduleOverview->refreshModuleStates();
    m_stack->setCurrentWidget(m_moduleOverview);
}

void MainWindow::onBackToTopicOverview() {
    if (m_currentModuleIndex >= 0 && m_currentModuleIndex < m_topicOverviews.size()) {
        m_topicOverviews[m_currentModuleIndex]->refreshScores();
        m_stack->setCurrentWidget(m_topicOverviews[m_currentModuleIndex]);
    }
}

void MainWindow::saveProgress()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save Progress",
                                                    "", "JSON Files (*.json);;All Files (*)");

    if(fileName.isEmpty())
        return;

    m_course->saveProgress(fileName);
    QMessageBox::information(this, "Save Complete", "Progress saved successfully.");
}

void MainWindow::loadProgress()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Load Progress",
                                                    "", "JSON Files (*.json);All Files (*)");

    if (fileName.isEmpty())
    {
        return;
    }

    Course* loadedCourse = new Course(fileName, this);

    if (loadedCourse->getModuleCount() == 0)
    {
        QMessageBox::warning(this, "Load Failed", "Could not use loaded course data.");
        loadedCourse->deleteLater();
        return;
    }

    m_course = loadedCourse;
    showModuleOverview();
}
