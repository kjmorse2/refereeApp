#include "course.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

Course::Course(QObject *parent)
    : QObject{parent}
{}

Course::Course(const QString& jsonFilePath, QObject* parent)
    : QObject(parent)
{
    QFile file(jsonFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open" << jsonFilePath;
        return;
    }

    QByteArray fileData = file.readAll();
    file.close();

    QJsonObject jsonObj = QJsonDocument::fromJson(fileData).object();

    if (jsonObj.contains("course") && jsonObj["course"].isObject()) {
        QJsonObject courseObj = jsonObj["course"].toObject();
        courseTitle = courseObj["title"].toString();

        QJsonArray modulesArray = courseObj["modules"].toArray();
        for (int i = 0; i < modulesArray.size(); ++i) {
            Module* mod = new Module(modulesArray[i].toObject(), this);
            modules.push_back(mod);
        }
    }
}

const vector<Module*>& Course::getModules() const
{
    return modules;
}

Module* Course::getModule(int index) const
{
    Q_ASSERT(index >= 0 && index < static_cast<int>(modules.size()));
    return modules[index];
}

int Course::getModuleCount() const
{
    return static_cast<int>(modules.size());
}
