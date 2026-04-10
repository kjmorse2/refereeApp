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

    /// \brief returns the title of the module.
    /// \return QString respresenting the title.
    QString getTitle();

    /// \brief returns the score the user has for this module.
    /// \return returns a double representing the score.
    double getScore();

signals:
};

#endif // MODULE_H
