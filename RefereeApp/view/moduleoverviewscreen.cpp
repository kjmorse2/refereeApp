#include "moduleoverviewscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QPainterPath>

namespace {

QString completionText(Module* module)
{
    if (module == nullptr)
    {
        return "0 / 0 topics completed.";
    }

    int completedTopics = 0;
    for (int i = 0; i < module->getTopicCount(); ++i)
    {
        if (module->isTopicCompleted(i))
            ++completedTopics;
    }

    return QString::number(completedTopics) + " / " + QString::number(module->getTopicCount()) + " topics completed.";
}

QPixmap lockPixmap(int size)
{
    QPixmap pix(size, size);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    const double s = size;
    // Shackle (the U-shape on top)
    QPen shacklePen(Qt::white, s * 0.08, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(shacklePen);
    p.setBrush(Qt::NoBrush);
    QRectF shackleRect(s * 0.3, s * 0.15, s * 0.4, s * 0.35);
    p.drawArc(shackleRect, 0, 180 * 16);

    // Body (rounded rect)
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::white);
    QRectF bodyRect(s * 0.22, s * 0.42, s * 0.56, s * 0.42);
    p.drawRoundedRect(bodyRect, s * 0.04, s * 0.04);

    p.end();
    return pix;
}

QPixmap checkPixmap(int size)
{
    QPixmap pix(size, size);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    const double s = size;
    QPen pen(Qt::white, s * 0.12, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    // Checkmark path: short leg then long leg
    p.drawLine(QPointF(s * 0.22, s * 0.52), QPointF(s * 0.42, s * 0.72));
    p.drawLine(QPointF(s * 0.42, s * 0.72), QPointF(s * 0.78, s * 0.30));

    p.end();
    return pix;
}

} // anonymous namespace

ModuleOverviewScreen::ModuleOverviewScreen(Course* course, QWidget *parent)
    : QWidget(parent), course(course)
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    // Back button
    auto *backBtn = new QPushButton("← Back", this);
    backBtn->setMinimumSize(110, 36);
    connect(backBtn, &QPushButton::clicked, this, &ModuleOverviewScreen::backClicked);
    outerLayout->insertWidget(0, backBtn, 0, Qt::AlignLeft);
    outerLayout->addStretch(1);

    auto *heading = new QLabel("Select a Module", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    const auto& modules = course->getModules();

    // One card-style button per module
    for (int i = 0; i < static_cast<int>(modules.size()); ++i)
    {
        Module *mod = modules[i];

        // Lock logic: module 0 always unlocked, module N unlocked iff module N-1 completed
        bool unlocked = (i == 0) || modules[i - 1]->isCompleted();
        bool completed = mod->isCompleted();

        auto *card = new QWidget(this);
        card->setFixedWidth(480);

        if (unlocked)
        {
            if (completed)
            {
                card->setStyleSheet("QWidget { border: 2px solid #28a745; border-radius: 8px; "
                                    "background: palette(base); padding: 12px; }");
            } else
            {
                card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                    "background: palette(base); padding: 12px; }");
            }
        } else
        {
            card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                "background: #e9ecef; padding: 12px; }");
        }

        auto *cardLayout = new QHBoxLayout(card);
        cardLayout->setContentsMargins(16, 16, 16, 16);
        cardLayout->setSpacing(16);

        // Number badge
        auto *badge = new QLabel(card);
        badge->setFixedSize(40, 40);
        badge->setAlignment(Qt::AlignCenter);

        if (completed)
        {
            badge->setPixmap(checkPixmap(24));
            badge->setStyleSheet("QLabel { background: #28a745; "
                                 "border-radius: 20px; border: none; padding: 0; }");
        } else if (unlocked)
        {
            badge->setText(QString::number(i + 1));
            badge->setStyleSheet("QLabel { background: #2c7be5; color: white; "
                                 "border-radius: 20px; font-weight: bold; font-size: 16px; "
                                 "border: none; padding: 0; }");
        } else
        {
            badge->setPixmap(lockPixmap(24));
            badge->setStyleSheet("QLabel { background: #adb5bd; "
                                 "border-radius: 20px; border: none; padding: 0; }");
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
        if (unlocked)
        {
            descLabel->setText(completionText(mod));
        } else
        {
            descLabel->setText("Locked");
            descLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
        }

        if (!unlocked)
            titleLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");

        textLayout->addWidget(titleLabel);
        textLayout->addWidget(descLabel);

        // Select button
        auto *selectBtn = new QPushButton("Start", card);
        selectBtn->setMinimumSize(80, 36);
        selectBtn->setEnabled(unlocked);

        if (!unlocked)
            selectBtn->setStyleSheet("QPushButton { background: #cccccc; color: #888888; }");

        connect(selectBtn, &QPushButton::clicked, this, [this, i]() {
            emit moduleSelected(i);
        });

        moduleCards.append(card);
        badges.append(badge);
        titles.append(titleLabel);
        descriptions.append(descLabel);
        startButtons.append(selectBtn);

        cardLayout->addWidget(badge);
        cardLayout->addLayout(textLayout, 1);
        cardLayout->addWidget(selectBtn, 0, Qt::AlignVCenter);

        outerLayout->addWidget(card, 0, Qt::AlignHCenter);
    }

    outerLayout->addStretch(1);
}

void ModuleOverviewScreen::refreshModuleStates()
{
    const auto& modules = course->getModules();
    const int moduleCount = static_cast<int>(modules.size());

    for (int i = 0; i < moduleCount; ++i)
    {
        Module* mod = modules[i];
        const bool unlocked = (i == 0) || modules[i - 1]->isCompleted();

        QWidget* card = moduleCards.value(i, nullptr);
        QLabel* badge = badges.value(i, nullptr);
        QLabel* titleLabel = titles.value(i, nullptr);
        QLabel* descLabel = descriptions.value(i, nullptr);
        QPushButton* startButton = startButtons.value(i, nullptr);

        if (card == nullptr || badge == nullptr || titleLabel == nullptr || descLabel == nullptr || startButton == nullptr)
            continue;

        if (unlocked)
        {
            const bool completed = mod->isCompleted();
            if (completed)
            {
                card->setStyleSheet("QWidget { border: 2px solid #28a745; border-radius: 8px; "
                                    "background: palette(base); padding: 12px; }");
                badge->setPixmap(checkPixmap(24));
                badge->setText(QString());
                badge->setStyleSheet("QLabel { background: #28a745; "
                                     "border-radius: 20px; border: none; padding: 0; }");
            } else
            {
                card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                    "background: palette(base); padding: 12px; }");
                badge->setPixmap(QPixmap());
                badge->setText(QString::number(i + 1));
                badge->setStyleSheet("QLabel { background: #2c7be5; color: white; "
                                     "border-radius: 20px; font-weight: bold; font-size: 16px; "
                                     "border: none; padding: 0; }");
            }
            titleLabel->setStyleSheet("");
            descLabel->setStyleSheet("");
            descLabel->setText(completionText(mod));
            startButton->setEnabled(true);
            startButton->setStyleSheet("");
        } else
        {
            card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                                "background: #e9ecef; padding: 12px; }");
            badge->setPixmap(lockPixmap(24));
            badge->setText(QString());
            badge->setStyleSheet("QLabel { background: #adb5bd; "
                                 "border-radius: 20px; border: none; padding: 0; }");
            titleLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
            descLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
            descLabel->setText("Locked");
            startButton->setEnabled(false);
            startButton->setStyleSheet("QPushButton { background: #cccccc; color: #888888; }");
        }
    }
}
