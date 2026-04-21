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
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "Could not open" << jsonFilePath;
        return;
    }

    QByteArray fileData = file.readAll();
    file.close();

    QJsonObject jsonObj = QJsonDocument::fromJson(fileData).object();

    if (jsonObj.contains("course") && jsonObj["course"].isObject())
    {
        QJsonObject courseObj = jsonObj["course"].toObject();
        courseTitle = courseObj["title"].toString();

        QJsonArray modulesArray = courseObj["modules"].toArray();
        for (int i = 0; i < modulesArray.size(); ++i)
        {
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

void Course::saveProgress(QString filePath)
{
    // Convert the modules vector into QJsonArray
    QJsonArray modulesJson;
    for(auto module : modules)
    {
        // Convert each module into a QJsonArray
        QJsonArray moduleJson;
        for(auto topic : module->getTopics())
        {
            QJsonObject topicJson = {
                {"title", topic->getTitle()},
                {"score", topic->getBestAccuracy()}
            };
            moduleJson.push_back(topicJson);
        }
        modulesJson.push_back(moduleJson);
    }

    QJsonObject courseJson = {
        {"modules", modulesJson}
    };

    QJsonDocument JSONDoc(courseJson);
    // write json to file
    QFile file(filePath);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        file.write(JSONDoc.toJson(QJsonDocument::Indented));
        file.close();
    }
}

void Course::loadProgress(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning() << "Could not open progress file:" << filePath;
        return;
    }

    QJsonObject courseJson = QJsonDocument::fromJson(file.readAll()).object();
    file.close();

    if (!courseJson.contains("modules"))
        return;

    QJsonArray modulesJson = courseJson["modules"].toArray();

    // Iterate by index so we can match saved data to the loaded course structure
    int moduleCount = qMin((int)modulesJson.size(), (int)modules.size());
    for (int m = 0; m < moduleCount; ++m)
    {
        QJsonArray moduleJson = modulesJson[m].toArray();
        const vector<Topic*>& topics = modules[m]->getTopics();

        int topicCount = qMin((int)moduleJson.size(), (int)topics.size());
        for (int t = 0; t < topicCount; ++t)
        {
            QJsonObject topicJson = moduleJson[t].toObject();

            // Recover the raw score from the saved accuracy and question count
            double accuracy = topicJson["score"].toDouble();
            int questionCount = topics[t]->getQuestionCount();
            int recoveredScore = qRound(accuracy * questionCount);

            topics[t]->updateScore(recoveredScore);
        }
    }
}
