#ifndef MODULE_H
#define MODULE_H

#include <QObject>
#include <QString>
#include <vector>
#include <QJsonObject>
#include "topic.h"

using std::vector;

class Module : public QObject
{
    Q_OBJECT
private:
    QString title;
    double score;
    vector<Topic*> topics;

public:
    explicit Module(QObject *parent = nullptr);
    
    /// \brief Constructs a Module from a JSON object.
    Module(const QJsonObject& json, QObject *parent = nullptr);

    void addTopic(Topic* topic);

    QString getTitle() const;

    Topic* getTopic(int index) const;

    const vector<Topic*>& getTopics() const;

    int getTopicCount() const;

    double getScore() const;

    bool isCompleted() const;

public slots: // ** My current plan is that if a user tries to select a module that isn't unlocked yet, we just do nothing. **
    /// \brief when a user selects a module from the view, this slot is called. It will emit a signal to update the view if
    ///     the module is unlocked.
    void moduleSelected();

signals:
    /// \brief emitted from moduleSelected when the user has selected an unlocked module.
    ///     Probably needs contain a reference to the module but don't know what that looks like yet.
    void validModuleSelected();
};

#endif // MODULE_H
