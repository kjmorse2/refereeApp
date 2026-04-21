/*
    @Date: 04/20/2026
    @Description: The model class representing the entire course curriculum.
                   Contains all modules and provides access to course data loaded from JSON.
                   Manages course-level progress and persistence.
 */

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
    /// \brief The title of the entire course.
    QString courseTitle;

    /// \brief Collection of all modules in the course.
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
    /// \brief Saves the user's progress to a JSON file.
    /// \param filePath Path to the file where progress should be saved.
    void saveProgress(QString filePath);

    /// \brief Loads user progress from a file
    /// \param QString representing the path to the desired file
    void loadProgress(const QString& filePath);
};

#endif // COURSE_H
