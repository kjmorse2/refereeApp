#pragma once
#include <QWidget>
#include <QVector>
#include "../model/module.h"

class ModuleOverviewScreen : public QWidget {
    Q_OBJECT

public:
    explicit ModuleOverviewScreen(QVector<Module*> &modules, QWidget *parent = nullptr);

signals:
    void moduleSelected(int moduleIndex);
};
