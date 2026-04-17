#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include <QWidget>

class StartScreen : public QWidget {
    Q_OBJECT

public:
    /// \brief Constructs the start screen UI.
    explicit StartScreen(QWidget *parent = nullptr);

signals:
    /// \brief Emitted when the Begin button is pressed.
    void startClicked();
    ///\brief Emitted when the Load Progress  button is pressed
    void loadClicked();
};

#endif // STARTSCREEN_H
