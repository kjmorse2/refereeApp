#include "explanationscreen.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

ExplanationScreen::ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent) :QWidget(parent)
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    // Back button
    auto *backBtn = new QPushButton("← Back", this);
    connect(backBtn, &QPushButton::clicked, this, &ExplanationScreen::backRequested);

    auto *heading = new QLabel("Explanations", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    m_topic = topic;
    m_topicIndex = topicIndex;
    m_currentSlideIndex = 0;

    m_textLabel = new QLabel(this);
    m_textLabel->setWordWrap(true);
    m_textLabel->setText(m_topic->getExplanation()->getText(m_currentSlideIndex));

    m_nextButton = new QPushButton("Next", this);

    outerLayout->addWidget(m_textLabel);
    outerLayout->addWidget(m_nextButton);

    connect(m_nextButton, &QPushButton::clicked, this, &ExplanationScreen::onNextClicked);
}

void ExplanationScreen::onNextClicked()
{
     m_currentSlideIndex++;
     if (m_currentSlideIndex >= m_topic->getExplanation()->getCount())
     {
        emit explanationsFinished(m_topicIndex);
     }
     else 
     {
        m_textLabel->setText(m_topic->getExplanation()->getText(m_currentSlideIndex));
     }

}
