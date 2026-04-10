#include "mainwindow.h"
#include "startscreen.h"
#include "moduleoverviewscreen.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Soccer Referee Training");
    setMinimumSize(700, 500);
    resize(800, 600);

    buildModuleData();

    m_stack = new QStackedWidget(this);
    setCentralWidget(m_stack);

    m_startScreen = new StartScreen(this);
    m_moduleOverview = new ModuleOverviewScreen(m_modules, this);

    m_stack->addWidget(m_startScreen);
    m_stack->addWidget(m_moduleOverview);

    m_stack->setCurrentWidget(m_startScreen);

    connect(m_startScreen, &StartScreen::startClicked,
            this, &MainWindow::showModuleOverview);

    connect(m_moduleOverview, &ModuleOverviewScreen::moduleSelected,
            this, &MainWindow::onModuleSelected);
}

void MainWindow::buildModuleData() {
    Module* m1 = new Module();
    Module* m2 = new Module();
    Module* m3 = new Module();


    m_modules = { m1, m2, m3 };
}
void MainWindow::showModuleOverview() {
    m_stack->setCurrentWidget(m_moduleOverview);
}

void MainWindow::onModuleSelected(int moduleIndex) {
    // TODO: create and push TopicOverviewScreen here
}

