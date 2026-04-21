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
      course(new Course(":/course.json", this))
{
    setWindowTitle("Soccer Referee Training");
    setMinimumSize(700, 500);
    resize(800, 600);

    stack = new QStackedWidget(this);
    setCentralWidget(stack);

    startScreen = new StartScreen(this);
    moduleOverview = new ModuleOverviewScreen(course, this);

    stack->addWidget(startScreen);
    stack->addWidget(moduleOverview);

    // Build a TopicOverviewScreen for each module from Course data
    for (int i = 0; i < course->getModuleCount(); ++i)
    {
        Module* mod = course->getModule(i);
        auto *topicScreen = new TopicOverviewScreen(mod, this);
        topicOverviews.append(topicScreen);
        stack->addWidget(topicScreen);
        connect(topicScreen, &TopicOverviewScreen::topicSelected, this, &MainWindow::onTopicSelected);
    }

    for (int moduleIndex = 0; moduleIndex < course->getModuleCount(); moduleIndex++)
    {
        Module* mod = course->getModule(moduleIndex);
        TopicOverviewScreen* topicOverview = topicOverviews[moduleIndex];
        for (int topicIndex = 0; topicIndex < mod->getTopicCount(); topicIndex++)
        {
            Topic* topic = mod->getTopic(topicIndex);

            // Keep overview lock states reactive when a topic is newly passed.
            connect(topic, &Topic::userPassedTopic, topicOverview, &TopicOverviewScreen::refreshScores);
            connect(topic, &Topic::userPassedTopic, moduleOverview, &ModuleOverviewScreen::refreshModuleStates);

            auto *explanationScreen = new ExplanationScreen(topic, topicIndex, this);
            explanationScreens.append(explanationScreen);
            stack->addWidget(explanationScreen);
            connect(explanationScreen, &ExplanationScreen::explanationsFinished, this, &MainWindow::onExplanationsFinished);
            connect(explanationScreen, &ExplanationScreen::backRequested, this, &MainWindow::onBackToTopicOverview);

            auto *questionScreen = new QuestionScreen(topic, topicIndex, this);
            questionScreens.append(questionScreen);
            stack->addWidget(questionScreen);
            connect(questionScreen, &QuestionScreen::questionsFinished, this, &MainWindow::onQuestionsFinished);
            connect(questionScreen, &QuestionScreen::backRequested, this, &MainWindow::onBackToTopicOverview);
        }
    }

    stack->setCurrentWidget(startScreen);

    connect(startScreen, &StartScreen::startClicked, this, &MainWindow::showModuleOverview);
    connect(startScreen, &StartScreen::saveClicked,this, &MainWindow::saveProgress);
    connect(startScreen, &StartScreen::loadClicked,this, &MainWindow::loadProgress);
    connect(moduleOverview, &ModuleOverviewScreen::moduleSelected, this, &MainWindow::onModuleSelected);

    // Back from module overview to start screen
    connect(moduleOverview, &ModuleOverviewScreen::backClicked,
            this, &MainWindow::onBackToStart);

    // Back from each topic overview to module overview
    for (auto *topicScreen : topicOverviews)
    {
        connect(topicScreen, &TopicOverviewScreen::backClicked,
                this, &MainWindow::onBackToModuleOverview);
    }
}

void MainWindow::showModuleOverview()
{
    moduleOverview->refreshModuleStates();
    stack->setCurrentWidget(moduleOverview);
}

void MainWindow::onModuleSelected(int moduleIndex)
{
    currentModuleIndex = moduleIndex;
    if (moduleIndex >= 0 && moduleIndex < topicOverviews.size())
    {
        topicOverviews[moduleIndex]->refreshScores();
        stack->setCurrentWidget(topicOverviews[moduleIndex]);
    }
}

void MainWindow::onTopicSelected(int topicIndex)
{
    int offset = 0;
    for (int i = 0; i < currentModuleIndex; i++)
    {
        offset += course->getModule(i)->getTopics().size();
    }
    explanationScreens[offset + topicIndex]->resetForTopicStart();
    stack->setCurrentWidget(explanationScreens[offset + topicIndex]);
}

void MainWindow::onExplanationsFinished(int topicIndex)
{
    int offset = 0;
    for (int i = 0; i < currentModuleIndex; i++)
    {
        offset += course->getModule(i)->getTopics().size();
    }
    questionScreens[offset + topicIndex]->resetForTopicStart();
    stack->setCurrentWidget(questionScreens[offset + topicIndex]);
}

void MainWindow::onQuestionsFinished(int topicIndex)
{
    Q_UNUSED(topicIndex);
    onBackToTopicOverview();
}

void MainWindow::onBackToStart()
{
    stack->setCurrentWidget(startScreen);
}

void MainWindow::onBackToModuleOverview()
{
    moduleOverview->refreshModuleStates();
    stack->setCurrentWidget(moduleOverview);
}

void MainWindow::onBackToTopicOverview()
{
    if (currentModuleIndex >= 0 && currentModuleIndex < topicOverviews.size())
    {
        topicOverviews[currentModuleIndex]->refreshScores();
        stack->setCurrentWidget(topicOverviews[currentModuleIndex]);
    }
}

void MainWindow::saveProgress()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save Progress",
                                                    "", "JSON Files (*.json);;All Files (*)");

    if(fileName.isEmpty())
        return;

    course->saveProgress(fileName);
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

    course = loadedCourse;
    showModuleOverview();
}
