#ifndef SOCCERFIELDWIDGET_H
#define SOCCERFIELDWIDGET_H

#include <QWidget>
#include "../model/soccerfield.h"

/// \brief Widget that visually renders the soccer field, players, and ball
class SoccerFieldWidget : public QWidget
{
    Q_OBJECT

    public:
        explicit SoccerFieldWidget(QWidget *parent = nullptr);

        /// \brief Updates the field state and triggers a repaint
        void setFieldState(const SoccerField& field);

    protected:
        /// \brief Qt calls this automatically whenever the widget needs to be drawn
        void paintEvent(QPaintEvent *event) override;
    
    private:
        ///\brief Snapshot of field data used for rendering
        SoccerField m_field;
};

#endif