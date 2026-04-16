#include "topicoverviewscreen.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

namespace {

QString formatScoreText(const Topic* topic)
{
    if (topic == nullptr) {
        return "0%";
    }

    const int percent = static_cast<int>(topic->getBestAccuracy() * 100.0);
    return QString::number(percent) + "%";
}

}

TopicOverviewScreen::TopicOverviewScreen(QVector<Topic*> &topics, QWidget *parent) : QWidget(parent)
{
    m_topics = topics;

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
    for (int i = 0; i < m_topics.size(); ++i) {
        Topic *top = m_topics[i];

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

        auto *titleLabel = new QLabel(top->getTitle(), card);
        QFont tFont = titleLabel->font();
        tFont.setPointSize(13);
        tFont.setBold(true);
        titleLabel->setFont(tFont);

        // Display Score
        const QString score = formatScoreText(top);
        auto *descLabel = new QLabel(score, card);
        descLabel->setWordWrap(true);
        QFont dFont = descLabel->font();
        dFont.setPointSize(11);
        descLabel->setFont(dFont);
        m_scoreLabels.append(descLabel);

        textLayout->addWidget(titleLabel);
        textLayout->addWidget(descLabel);

        // Select button
        auto *selectBtn = new QPushButton("Start", card);
        selectBtn->setFixedSize(80, 36);
        selectBtn->setProperty("topicIndex", i);
        connect(selectBtn, &QPushButton::clicked, this, [this, i]() {emit topicSelected(i);});

        cardLayout->addWidget(badge);
        cardLayout->addLayout(textLayout, 1);
        cardLayout->addWidget(selectBtn, 0, Qt::AlignVCenter);

        outerLayout->addWidget(card, 0, Qt::AlignHCenter);
    }

    outerLayout->addStretch();
}

void TopicOverviewScreen::refreshScores()
{
    const int labelCount = qMin(m_topics.size(), m_scoreLabels.size());
    for (int i = 0; i < labelCount; ++i) {
        m_scoreLabels[i]->setText(formatScoreText(m_topics[i]));
    }
}
