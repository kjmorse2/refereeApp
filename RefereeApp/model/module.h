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

signals:
};

#endif // MODULE_H
