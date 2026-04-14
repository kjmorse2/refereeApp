#include "explanationscreen.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

ExplanationScreen::ExplanationScreen(Topic* topic, QWidget *parent) :QWidget(parent) 
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setAlignment(Qt::AlignCenter);
    outerLayout->setSpacing(20);

    auto *heading = new QLabel("Explanations", this);
    heading->setAlignment(Qt::AlignCenter);
    QFont hFont = heading->font();
    hFont.setPointSize(20);
    hFont.setBold(true);
    heading->setFont(hFont);
    outerLayout->addWidget(heading);

    m_topic = topic;
    m_currentIndex = 0;

    m_textLabel = new QLabel(this);
    m_textLabel->setWordWrap(true);
    m_textLabel->setText(m_topic->getExplanation()->getText(m_currentIndex));

    m_nextButton = new QPushButton("Next", this);

    outerLayout->addWidget(m_textLabel);
    outerLayout->addWidget(m_nextButton);

    connect(m_nextButton, &QPushButton::clicked, this, &ExplanationScreen::onNextClicked);

}

void ExplanationScreen::onNextClicked()
{
     m_currentIndex++;
     if (m_currentIndex >= m_topic->getExplanation()->getCount())
     {
        emit explanationsFinished();
     }
     else 
     {
        m_textLabel->setText(m_topic->getExplanation()->getText(m_currentIndex));
     }

}
