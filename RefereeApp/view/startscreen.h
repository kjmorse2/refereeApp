#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include <QWidget>

class StartScreen : public QWidget {
    Q_OBJECT

public:
    explicit StartScreen(QWidget *parent = nullptr);

signals:
    void startClicked();
};

#endif // STARTSCREEN_H
