#include "startscreen.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

StartScreen::StartScreen(QWidget *parent) : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(28, 28, 28, 28);
    layout->setSpacing(20);

    auto *heroCard = new QFrame(this);
    heroCard->setObjectName("lessonCard");
    auto *heroLayout = new QVBoxLayout(heroCard);
    heroLayout->setContentsMargins(36, 36, 36, 36);
    heroLayout->setSpacing(14);

    auto *eyebrow = new QLabel("SOCCER REFEREE ACADEMY", heroCard);
    eyebrow->setObjectName("eyebrowLabel");
    eyebrow->setAlignment(Qt::AlignCenter);

    auto *title = new QLabel("Learn the whistle.\nRead the pitch.", heroCard);
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    QFont titleFont = title->font();
    titleFont.setPointSize(30);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto *subtitle = new QLabel("Build confidence with quick lessons, visual scenarios, and match-day decisions.", heroCard);
    subtitle->setObjectName("bodyLabel");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setWordWrap(true);

    auto *buttonColumn = new QVBoxLayout();
    buttonColumn->setSpacing(12);

    auto *startBtn = new QPushButton("Start Training", heroCard);
    startBtn->setObjectName("primaryButton");
    startBtn->setMinimumSize(220, 52);

    auto *loadBtn = new QPushButton("Load Progress", heroCard);
    loadBtn->setObjectName("secondaryButton");
    loadBtn->setMinimumSize(220, 48);

    auto *saveBtn = new QPushButton("Save Progress", heroCard);
    saveBtn->setObjectName("secondaryButton");
    saveBtn->setMinimumSize(220, 48);

    buttonColumn->addWidget(startBtn, 0, Qt::AlignHCenter);
    buttonColumn->addWidget(loadBtn, 0, Qt::AlignHCenter);
    buttonColumn->addWidget(saveBtn, 0, Qt::AlignHCenter);

    heroLayout->addWidget(eyebrow);
    heroLayout->addWidget(title);
    heroLayout->addWidget(subtitle);
    heroLayout->addSpacing(8);
    heroLayout->addLayout(buttonColumn);

    layout->addStretch();
    layout->addWidget(heroCard, 0, Qt::AlignCenter);
    layout->addStretch();

    connect(startBtn, &QPushButton::clicked, this, &StartScreen::startClicked);
    connect(loadBtn, &QPushButton::clicked, this, &StartScreen::loadClicked);
    connect(saveBtn, &QPushButton::clicked, this, &StartScreen::saveClicked);
}
