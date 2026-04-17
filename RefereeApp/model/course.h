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
    /// \brief Constructs an empty course.
    explicit Course(QObject *parent = nullptr);

    /// \brief Loads a course from a JSON file.
    Course(const QString& jsonFilePath, QObject* parent = nullptr);

    /// \brief Returns all modules in course order.
    const vector<Module*>& getModules() const;
    /// \brief Returns a module by index.
    /// \param index Zero-based module index.
    Module* getModule(int index) const;
    /// \brief Returns module count.
    int getModuleCount() const;

public slots:
    /// \brief saves the user's progress to a JSON file
    void saveProgress(QString filePath);

signals:
};

#endif // COURSE_H
