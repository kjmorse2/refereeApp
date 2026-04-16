#include "moduleoverviewscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

namespace {

QString completionText(Module* module)
{
    if (module == nullptr) {
        return "0 / 0 topics completed.";
    }

    const auto topics = module->getTopics();
    int completedTopics = 0;
    for (Topic* topic : topics) {
        if (topic != nullptr && topic->passed()) {
            ++completedTopics;
        }
    }

    return QString::number(completedTopics) + " / " + QString::number(static_cast<int>(topics.size())) + " topics completed.";
}

}

ModuleOverviewScreen::ModuleOverviewScreen(Course* course, QWidget *parent)
    : QWidget(parent), m_course(course)
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    // Back button
    auto *backBtn = new QPushButton("← Back", this);
    backBtn->setFixedSize(80, 32);
    connect(backBtn, &QPushButton::clicked, this, &ModuleOverviewScreen::backClicked);
    outerLayout->insertWidget(0, backBtn, 0, Qt::AlignLeft);

    auto *heading = new QLabel("Select a Module", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    const auto& modules = m_course->getModules();

    // One card-style button per module
    for (int i = 0; i < static_cast<int>(modules.size()); ++i) {
        Module *mod = modules[i];

        // Lock logic: module 0 always unlocked, module N unlocked iff module N-1 completed
        bool unlocked = (i == 0) || modules[i - 1]->isCompleted();

        auto *card = new QWidget(this);
        card->setFixedWidth(480);

        if (unlocked) {
            card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                "background: palette(base); padding: 12px; }");
        } else {
            card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                "background: #e9ecef; padding: 12px; }");
        }

        auto *cardLayout = new QHBoxLayout(card);
        cardLayout->setContentsMargins(16, 16, 16, 16);
        cardLayout->setSpacing(16);

        // Number badge
        auto *badge = new QLabel(QString::number(i + 1), card);
        badge->setFixedSize(40, 40);
        badge->setAlignment(Qt::AlignCenter);

        if (unlocked) {
            badge->setStyleSheet("QLabel { background: #2c7be5; color: white; "
                                 "border-radius: 20px; font-weight: bold; font-size: 16px; "
                                 "border: none; padding: 0; }");
        } else {
            badge->setText(QStringLiteral("\xF0\x9F\x94\x92")); // lock emoji
            badge->setStyleSheet("QLabel { background: #adb5bd; color: white; "
                                 "border-radius: 20px; font-weight: bold; font-size: 16px; "
                                 "border: none; padding: 0; }");
        }

        // Text area
        auto *textLayout = new QVBoxLayout();
        textLayout->setSpacing(4);

        auto *titleLabel = new QLabel(mod->getTitle(), card);
        QFont tFont = titleLabel->font();
        tFont.setPointSize(13);
        tFont.setBold(true);
        titleLabel->setFont(tFont);

        auto *descLabel = new QLabel(card);
        descLabel->setWordWrap(true);
        QFont dFont = descLabel->font();
        dFont.setPointSize(11);
        descLabel->setFont(dFont);

        // Display how many topics are complete
        if (unlocked) {
            descLabel->setText(completionText(mod));
        } else {
            descLabel->setText("Locked");
            descLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
        }

        if (!unlocked) {
            titleLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
        }

        textLayout->addWidget(titleLabel);
        textLayout->addWidget(descLabel);

        // Select button
        auto *selectBtn = new QPushButton("Start", card);
        selectBtn->setFixedSize(80, 36);
        selectBtn->setEnabled(unlocked);

        if (!unlocked) {
            selectBtn->setStyleSheet("QPushButton { background: #cccccc; color: #888888; }");
        }

        connect(selectBtn, &QPushButton::clicked, this, [this, i]() {
            emit moduleSelected(i);
        });

        m_moduleCards.append(card);
        m_badges.append(badge);
        m_titles.append(titleLabel);
        m_descriptions.append(descLabel);
        m_startButtons.append(selectBtn);

        cardLayout->addWidget(badge);
        cardLayout->addLayout(textLayout, 1);
        cardLayout->addWidget(selectBtn, 0, Qt::AlignVCenter);

        outerLayout->addWidget(card, 0, Qt::AlignHCenter);
    }

    outerLayout->addStretch();
}

void ModuleOverviewScreen::refreshModuleStates()
{
    const auto& modules = m_course->getModules();
    const int moduleCount = static_cast<int>(modules.size());

    for (int i = 0; i < moduleCount; ++i) {
        Module* mod = modules[i];
        const bool unlocked = (i == 0) || modules[i - 1]->isCompleted();

        QWidget* card = m_moduleCards.value(i, nullptr);
        QLabel* badge = m_badges.value(i, nullptr);
        QLabel* titleLabel = m_titles.value(i, nullptr);
        QLabel* descLabel = m_descriptions.value(i, nullptr);
        QPushButton* startButton = m_startButtons.value(i, nullptr);

        if (card == nullptr || badge == nullptr || titleLabel == nullptr || descLabel == nullptr || startButton == nullptr) {
            continue;
        }

        if (unlocked) {
            card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                "background: palette(base); padding: 12px; }");
            badge->setText(QString::number(i + 1));
            badge->setStyleSheet("QLabel { background: #2c7be5; color: white; "
                                 "border-radius: 20px; font-weight: bold; font-size: 16px; "
                                 "border: none; padding: 0; }");
            titleLabel->setStyleSheet("");
            descLabel->setStyleSheet("");
            descLabel->setText(completionText(mod));
            startButton->setEnabled(true);
            startButton->setStyleSheet("");
        } else {
            card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                "background: #e9ecef; padding: 12px; }");
            badge->setText(QStringLiteral("\xF0\x9F\x94\x92"));
            badge->setStyleSheet("QLabel { background: #adb5bd; color: white; "
                                 "border-radius: 20px; font-weight: bold; font-size: 16px; "
                                 "border: none; padding: 0; }");
            titleLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
            descLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
            descLabel->setText("Locked");
            startButton->setEnabled(false);
            startButton->setStyleSheet("QPushButton { background: #cccccc; color: #888888; }");
        }
    }
}
