/*
    @Date: 04/20/2026
    @Description: The view class for the application start screen. Provides entry point
                   with Begin, Load, and Save buttons for course navigation.
 */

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
    /// \brief Emitted when the Load Progress button is pressed.
    void loadClicked();
    /// \brief Emitted when the Save Progress button is pressed.
    void saveClicked();
};

#endif // STARTSCREEN_H
