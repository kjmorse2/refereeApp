#include "startscreen.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

StartScreen::StartScreen(QWidget *parent) : QWidget(parent) {
    auto *layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(24);

    auto *title = new QLabel("Soccer Referee\nTraining Program", this);
    title->setAlignment(Qt::AlignCenter);
    QFont titleFont = title->font();
    titleFont.setPointSize(28);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto *subtitle = new QLabel("Learn the rules of refereeing\nthrough interactive modules.", this);
    subtitle->setAlignment(Qt::AlignCenter);
    QFont subFont = subtitle->font();
    subFont.setPointSize(13);
    subtitle->setFont(subFont);

    // Start button
    auto *startBtn = new QPushButton("Begin", this);
    startBtn->setFixedSize(160, 48);
    QFont btnFont = startBtn->font();
    btnFont.setPointSize(13);
    startBtn->setFont(btnFont);

    // Load button
    auto *loadBtn = new QPushButton("Load Progress", this);
    loadBtn->setFixedSize(160, 48);
    loadBtn->setFont(btnFont);

    // Save button
    auto *saveBtn = new QPushButton("Save Progress", this);
    saveBtn->setFixedSize(160, 48);
    saveBtn->setFont(btnFont);

    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(16);
    layout->addWidget(startBtn, 0, Qt::AlignCenter);
    layout->addWidget(loadBtn, 0, Qt::AlignCenter);
    layout->addWidget(saveBtn, 0, Qt::AlignCenter);
    layout->addStretch();

    connect(startBtn, &QPushButton::clicked, this, &StartScreen::startClicked);

    connect(loadBtn, &QPushButton::clicked, this, &StartScreen::loadClicked);

    connect(saveBtn, &QPushButton::clicked, this, &StartScreen::saveClicked);
}
