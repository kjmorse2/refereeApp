#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QVector>
#include "../model/course.h"

class StartScreen;
class ModuleOverviewScreen;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void showModuleOverview();
    void onModuleSelected(int moduleIndex);

private:
    QStackedWidget       *m_stack;
    StartScreen          *m_startScreen;
    ModuleOverviewScreen *m_moduleOverview;
    QVector<Module*>       m_modules;

    void buildModuleData();
};
