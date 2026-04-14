#include "soccerfieldwidget.h"

SoccerFieldWidget::SoccerFieldWidget(QWidget *parent)
    : QWidget{parent}
{}

void SoccerFieldWidget::setFieldState(const SoccerField& field)
{
    m_field = field;
    update();
}

void SoccerFieldWidget::paintEvent(QPaintEvent *event)
{

    Q_UNUSED(event);
}