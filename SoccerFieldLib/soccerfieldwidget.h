#ifndef SOCCERFIELDWIDGET_H
#define SOCCERFIELDWIDGET_H

#include <QWidget>
#include <QRectF>
#include <QPixmap>

class QPushButton;

#include "soccerfield.h"

enum class FieldOrientation
{
    Horizontal,
    Vertical
};

class SOCCERFIELDLIB_EXPORT SoccerFieldWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SoccerFieldWidget(QWidget *parent = nullptr);

    void setModel(SoccerFieldModel* model);
    SoccerFieldModel* model() const;

    void setOrientation(FieldOrientation orientation);
    FieldOrientation orientation() const;

    void setFocusRegionNormalized(const QRectF& normalizedRegion);
    QRectF focusRegionNormalized() const;
    void setReplayEnabled(bool enabled);

signals:
    void replayRequested();

public slots:
    void refresh();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    QRectF clampedNormalizedRegion(const QRectF& normalizedRegion) const;
    QRectF orientedFieldRect(float fieldWidth, float fieldHeight) const;
    QPointF toOrientedPoint(const b2Vec2& worldPoint, float fieldWidth) const;
    void ensureFieldBackground(float fieldWidth, float fieldHeight);
    void rebuildFieldBackground(float fieldWidth, float fieldHeight);

    SoccerFieldModel* m_model;
    FieldOrientation m_orientation;
    QRectF m_focusRegionNormalized;
    QPixmap m_fieldBackground;
    float m_backgroundPixelsPerMeter;
    float m_cachedFieldWidth;
    float m_cachedFieldHeight;
    FieldOrientation m_cachedOrientation;
    QPushButton* m_replayButton;
};

#endif