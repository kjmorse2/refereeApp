/*
    @Date: 04/20/2026
    @Description: The main window class managing screen navigation. Creates all screens
                   via QStackedWidget and wires signal/slot connections for course progression.
 */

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
    /// \brief Builds all primary screens and wires navigation between them.
    /// \param parent - parent widget
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    /// \brief Shows the module overview screen.
    void showModuleOverview();
    /// \brief Handles module selection from module overview.
    void onModuleSelected(int moduleIndex);
    /// \brief Handles topic selection from topic overview.
    void onTopicSelected(int topicIndex);
    /// \brief Advances from explanation flow to question flow.
    void onExplanationsFinished(int topicIndex);
    /// \brief Handles completion of all topic questions.
    void onQuestionsFinished(int topicIndex);
    /// \brief Navigates back to start screen.
    void onBackToStart();
    /// \brief Navigates back to module overview.
    void onBackToModuleOverview();
    /// \brief Navigates back to the current module topic overview.
    void onBackToTopicOverview();
    /// \brief Prompts the user for a file name and saves current course progress to JSON.
    void saveProgress();
    /// \brief Prompts the user to select a file, then loads course/progress data into the application.
    void loadProgress();

private:
    QStackedWidget *stack;
    StartScreen *startScreen;
    ModuleOverviewScreen *moduleOverview;
    QVector<TopicOverviewScreen*> topicOverviews;
    QVector<ExplanationScreen*> explanationScreens;
    QVector<QuestionScreen*> questionScreens;
    int currentModuleIndex;

    Course *course;
};
