#include "topicoverviewscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>

namespace {

QString formatScoreText(const Topic* topic)
{
    if (topic == nullptr) {
        return "0%";
    }

    const int percent = static_cast<int>(topic->getBestAccuracy() * 100.0);
    return QString::number(percent) + "%";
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
    p.drawLine(QPointF(s * 0.22, s * 0.52), QPointF(s * 0.42, s * 0.72));
    p.drawLine(QPointF(s * 0.42, s * 0.72), QPointF(s * 0.78, s * 0.30));

    p.end();
    return pix;
}

QPixmap lockPixmap(int size)
{
    QPixmap pix(size, size);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);

    const double s = size;
    QPen shacklePen(Qt::white, s * 0.08, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(shacklePen);
    p.setBrush(Qt::NoBrush);
    QRectF shackleRect(s * 0.3, s * 0.15, s * 0.4, s * 0.35);
    p.drawArc(shackleRect, 0, 180 * 16);

    p.setPen(Qt::NoPen);
    p.setBrush(Qt::white);
    QRectF bodyRect(s * 0.22, s * 0.42, s * 0.56, s * 0.42);
    p.drawRoundedRect(bodyRect, s * 0.04, s * 0.04);

    p.end();
    return pix;
}

}

TopicOverviewScreen::TopicOverviewScreen(Module* module, QWidget *parent) : QWidget(parent), m_module(module)
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    // Back button
    auto *backBtn = new QPushButton("← Back", this);
    backBtn->setFixedSize(80, 32);
    connect(backBtn, &QPushButton::clicked, this, &TopicOverviewScreen::backClicked);
    outerLayout->addWidget(backBtn, 0, Qt::AlignLeft);

    auto *heading = new QLabel("Select a topic", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    // One card-style button per topic
    const int topicCount = (m_module != nullptr) ? m_module->getTopicCount() : 0;
    for (int i = 0; i < topicCount; ++i) {
        Topic *top = m_module->getTopic(i);

        auto *card = new QWidget(this);
        card->setFixedWidth(480);

        auto *cardLayout = new QHBoxLayout(card);
        cardLayout->setContentsMargins(16, 16, 16, 16);
        cardLayout->setSpacing(16);

        // Number badge
        auto *badge = new QLabel(card);
        badge->setFixedSize(40, 40);
        badge->setAlignment(Qt::AlignCenter);

        // Text area
        auto *textLayout = new QVBoxLayout();
        textLayout->setSpacing(4);

        auto *titleLabel = new QLabel(top->getTitle(), card);
        QFont tFont = titleLabel->font();
        tFont.setPointSize(13);
        tFont.setBold(true);
        titleLabel->setFont(tFont);

        // Display Score
        auto *descLabel = new QLabel(card);
        descLabel->setWordWrap(true);
        QFont dFont = descLabel->font();
        dFont.setPointSize(11);
        descLabel->setFont(dFont);

        m_cards.append(card);
        m_badges.append(badge);
        m_scoreLabels.append(descLabel);

        textLayout->addWidget(titleLabel);
        textLayout->addWidget(descLabel);

        // Select button
        auto *selectBtn = new QPushButton("Start", card);
        selectBtn->setMinimumSize(80, 36);
        selectBtn->setProperty("topicIndex", i);
        m_startButtons.append(selectBtn);
        connect(selectBtn, &QPushButton::clicked, this, [this, i]() {emit topicSelected(i);});

        applyTopicStyle(i);

        cardLayout->addWidget(badge);
        cardLayout->addLayout(textLayout, 1);
        cardLayout->addWidget(selectBtn, 0, Qt::AlignVCenter);

        outerLayout->addWidget(card, 0, Qt::AlignHCenter);
    }

    outerLayout->addStretch();
}

void TopicOverviewScreen::refreshScores()
{
    if (m_module == nullptr) {
        return;
    }

    for (int i = 0; i < m_module->getTopicCount(); ++i) {
        applyTopicStyle(i);
    }
}

void TopicOverviewScreen::applyTopicStyle(int index)
{
    if (m_module == nullptr || index < 0 || index >= m_module->getTopicCount())
        return;

    Topic* top = m_module->getTopic(index);
    const bool unlocked = m_module->isTopicUnlocked(index);
    const bool completed = m_module->isTopicCompleted(index);
    QWidget* card = m_cards.value(index, nullptr);
    QLabel* badge = m_badges.value(index, nullptr);
    QLabel* scoreLabel = m_scoreLabels.value(index, nullptr);
    QPushButton* startButton = m_startButtons.value(index, nullptr);
    if (!card || !badge || !scoreLabel || !startButton)
        return;

    if (completed) {
        card->setStyleSheet("QWidget { border: 2px solid #28a745; border-radius: 8px; "
                            "background: palette(base); padding: 12px; }");
        badge->setPixmap(checkPixmap(24));
        badge->setText(QString());
        badge->setStyleSheet("QLabel { background: #28a745; "
                             "border-radius: 20px; border: none; padding: 0; }");
        scoreLabel->setStyleSheet("");
        scoreLabel->setText(formatScoreText(top));
        startButton->setEnabled(true);
        startButton->setStyleSheet("");
    } else if (unlocked) {
        card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                            "background: palette(base); padding: 12px; }");
        badge->setPixmap(QPixmap());
        badge->setText(QString::number(index + 1));
        badge->setStyleSheet("QLabel { background: #2c7be5; color: white; "
                             "border-radius: 20px; font-weight: bold; font-size: 16px; "
                             "border: none; padding: 0; }");
        scoreLabel->setStyleSheet("");
        scoreLabel->setText(formatScoreText(top));
        startButton->setEnabled(true);
        startButton->setStyleSheet("");
    } else {
        card->setStyleSheet("QWidget { border: 1px solid #cccccc; border-radius: 8px; "
                            "background: #e9ecef; padding: 12px; }");
        badge->setPixmap(lockPixmap(24));
        badge->setText(QString());
        badge->setStyleSheet("QLabel { background: #adb5bd; "
                             "border-radius: 20px; border: none; padding: 0; }");
        scoreLabel->setStyleSheet("QLabel { color: #6c757d; border: none; }");
        scoreLabel->setText("Locked");
        startButton->setEnabled(false);
        startButton->setStyleSheet("QPushButton { background: #cccccc; color: #888888; }");
    }
}
