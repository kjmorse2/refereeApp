#ifndef COURSE_H
#define COURSE_H

#include <QObject>

class Course : public QObject
{
    Q_OBJECT
public:
    explicit Course(QObject *parent = nullptr);

signals:
};

#endif // COURSE_H
