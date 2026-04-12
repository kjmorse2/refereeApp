#ifndef COURSE_H
#define COURSE_H

#include <QObject>
#include <QString>
#include <vector>
#include "module.h"

using std::vector;

class Course : public QObject
{
    Q_OBJECT
private:
    QString courseTitle;
    vector<Module*> modules;

public:
    explicit Course(QObject *parent = nullptr);

    /// \brief Loads a course from a JSON file.
    Course(const QString& jsonFilePath, QObject* parent = nullptr);

    const vector<Module*>& getModules() const;
    Module* getModule(int index) const;
    int getModuleCount() const;

signals:
};

#endif // COURSE_H
