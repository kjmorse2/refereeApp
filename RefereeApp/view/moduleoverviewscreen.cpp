#include "moduleoverviewscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

ModuleOverviewScreen::ModuleOverviewScreen(QVector<Module*> &modules, QWidget *parent) : QWidget(parent)
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    auto *heading = new QLabel("Select a Module", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    // One card-style button per module
    for (int i = 0; i < modules.size(); ++i) {
        Module *&mod = modules[i];

        auto *card = new QWidget(this);
        card->setFixedWidth(480);
        card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; " "background: palette(base); padding: 12px; }");

        auto *cardLayout = new QHBoxLayout(card);
        cardLayout->setContentsMargins(16, 16, 16, 16);
        cardLayout->setSpacing(16);

        // Number badge
        auto *badge = new QLabel(QString::number(i + 1), card);
        badge->setFixedSize(40, 40);
        badge->setAlignment(Qt::AlignCenter);
        badge->setStyleSheet("QLabel { background: #2c7be5; color: white; " "border-radius: 20px; font-weight: bold; font-size: 16px; " "border: none; padding: 0; }");

        // Text area
        auto *textLayout = new QVBoxLayout();
        textLayout->setSpacing(4);

        auto *titleLabel = new QLabel(mod->getTitle(), card);
        QFont tFont = titleLabel->font();
        tFont.setPointSize(13);
        tFont.setBold(true);
        titleLabel->setFont(tFont);

        QString score = score.fromStdString(std::to_string(mod->getScore()));
        auto *descLabel = new QLabel(score, card);
        descLabel->setWordWrap(true);
        QFont dFont = descLabel->font();
        dFont.setPointSize(11);
        descLabel->setFont(dFont);

        textLayout->addWidget(titleLabel);
        textLayout->addWidget(descLabel);

        // Select button
        auto *selectBtn = new QPushButton("Start", card);
        selectBtn->setFixedSize(80, 36);
        selectBtn->setProperty("moduleIndex", i);
        connect(selectBtn, &QPushButton::clicked, this, [this, i]() {
            emit moduleSelected(i);
        });

        cardLayout->addWidget(badge);
        cardLayout->addLayout(textLayout, 1);
        cardLayout->addWidget(selectBtn, 0, Qt::AlignVCenter);

        outerLayout->addWidget(card, 0, Qt::AlignHCenter);
    }

    outerLayout->addStretch();
}
