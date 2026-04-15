#ifndef EXPLANATIONSCREEN_H
#define EXPLANATIONSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "../model/topic.h"

class ExplanationScreen : public QWidget
{
    Q_OBJECT

public:
    explicit ExplanationScreen(Topic* topic, int topicIndex, QWidget *parent = nullptr);

signals:
    void explanationsFinished(int topicIndex);
    void backRequested();

private slots:
    void onNextClicked();

private:
    Topic* m_topic;
    int m_topicIndex;
    int m_currentSlideIndex;
    QLabel* m_textLabel;
    QPushButton* m_nextButton;
};

#endif // EXPLANATIONSCREEN_H
