#include "soccerfieldwidget.h"

#include <QColor>
#include <QPainter>
#include <QPaintEvent>
#include <QRectF>
#include <QPushButton>
#include <QResizeEvent>

SoccerFieldWidget::SoccerFieldWidget(QWidget *parent)
    : QWidget{parent}
    , m_model(nullptr)
    , m_orientation(FieldOrientation::Horizontal)
    , m_focusRegionNormalized(0.0, 0.0, 1.0, 1.0)
    , m_backgroundPixelsPerMeter(20.0f)
    , m_cachedFieldWidth(-1.0f)
    , m_cachedFieldHeight(-1.0f)
    , m_cachedOrientation(FieldOrientation::Horizontal)
    , m_replayButton(new QPushButton("Replay", this))
{
    m_replayButton->setEnabled(false);
    m_replayButton->setFixedHeight(30);
    m_replayButton->setFixedWidth(92);
    connect(m_replayButton, &QPushButton::clicked, this, &SoccerFieldWidget::replayRequested);
}

void SoccerFieldWidget::setModel(SoccerFieldModel* model)
{
    m_model = model;
    update();
}

SoccerFieldModel* SoccerFieldWidget::model() const
{
    return m_model;
}

void SoccerFieldWidget::setOrientation(FieldOrientation orientation)
{
    if (m_orientation == orientation) {
        return;
    }
    m_orientation = orientation;
    update();
}

FieldOrientation SoccerFieldWidget::orientation() const
{
    return m_orientation;
}

void SoccerFieldWidget::setFocusRegionNormalized(const QRectF& normalizedRegion)
{
    m_focusRegionNormalized = clampedNormalizedRegion(normalizedRegion);
    update();
}

QRectF SoccerFieldWidget::focusRegionNormalized() const
{
    return m_focusRegionNormalized;
}

void SoccerFieldWidget::setReplayEnabled(bool enabled)
{
    m_replayButton->setEnabled(enabled);
}

void SoccerFieldWidget::refresh()
{
    update();
}

void SoccerFieldWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.fillRect(rect(), QColor(22, 93, 42));

    if (m_model == nullptr) {
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, "No field model connected");
        return;
    }

    const float fieldWidth = m_model->fieldWidthMeters();
    const float fieldHeight = m_model->fieldHeightMeters();
    if (fieldWidth <= 0.0f || fieldHeight <= 0.0f) {
        return;
    }

    ensureFieldBackground(fieldWidth, fieldHeight);

    const QRectF fullOrientedRect = orientedFieldRect(fieldWidth, fieldHeight);

    QRectF focusedWorldRect(
        m_focusRegionNormalized.left() * fieldWidth,
        m_focusRegionNormalized.top() * fieldHeight,
        m_focusRegionNormalized.width() * fieldWidth,
        m_focusRegionNormalized.height() * fieldHeight);

    QRectF focusedOrientedRect;
    if (m_orientation == FieldOrientation::Horizontal) {
        focusedOrientedRect = focusedWorldRect;
    } else {
        // Convert world-space focus rectangle into the rotated oriented-space view.
        focusedOrientedRect = QRectF(
            focusedWorldRect.top(),
            fieldWidth - (focusedWorldRect.left() + focusedWorldRect.width()),
            focusedWorldRect.height(),
            focusedWorldRect.width());
    }

    constexpr int margin = 20;
    const QRectF available = rect().adjusted(margin, margin, -margin, -margin);
    const float fieldAspect = static_cast<float>(focusedOrientedRect.width() / focusedOrientedRect.height());
    const float availableAspect = static_cast<float>(available.width() / available.height());

    QRectF fieldRect = available;
    if (availableAspect > fieldAspect) {
        const float adjustedWidth = available.height() * fieldAspect;
        const float xOffset = (available.width() - adjustedWidth) * 0.5f;
        fieldRect = QRectF(available.left() + xOffset, available.top(), adjustedWidth, available.height());
    } else {
        const float adjustedHeight = available.width() / fieldAspect;
        const float yOffset = (available.height() - adjustedHeight) * 0.5f;
        fieldRect = QRectF(available.left(), available.top() + yOffset, available.width(), adjustedHeight);
    }

    const auto mapToScreen = [&](const b2Vec2& worldPoint) {
        // Project world coordinates into oriented coordinates, then normalize inside focus rect.
        const QPointF orientedPoint = toOrientedPoint(worldPoint, fieldWidth);
        const float xNormalized = (orientedPoint.x() - focusedOrientedRect.left()) / focusedOrientedRect.width();
        const float yNormalized = (orientedPoint.y() - focusedOrientedRect.top()) / focusedOrientedRect.height();
        const float x = fieldRect.left() + xNormalized * fieldRect.width();
        const float y = fieldRect.top() + yNormalized * fieldRect.height();
        return QPointF(x, y);
    };

    const auto metersToPixels = [&](float meters) {
        const float xScale = fieldRect.width() / focusedOrientedRect.width();
        const float yScale = fieldRect.height() / focusedOrientedRect.height();
        const float scale = qMin(xScale, yScale);
        return meters * scale;
    };

    const QRectF sourceRectPixels(
        (focusedOrientedRect.left() - fullOrientedRect.left()) * m_backgroundPixelsPerMeter,
        (focusedOrientedRect.top() - fullOrientedRect.top()) * m_backgroundPixelsPerMeter,
        focusedOrientedRect.width() * m_backgroundPixelsPerMeter,
        focusedOrientedRect.height() * m_backgroundPixelsPerMeter);

    // Draw only the focused portion of the pre-rendered static field background.
    painter.drawPixmap(fieldRect, m_fieldBackground, sourceRectPixels);

    for (const PlayerSnapshot& player : m_model->players()) {
        const QPointF position = mapToScreen(player.position);
        const float radius = metersToPixels(player.radius);

        const QColor fillColor = (player.team == TeamId::Attacker)
            ? QColor(45, 105, 255)
            : QColor(220, 65, 65);

        painter.setBrush(fillColor);
        painter.setPen(QPen(Qt::black, 1));
        painter.drawEllipse(position, radius, radius);

        QFont labelFont = painter.font();
        labelFont.setBold(true);
        labelFont.setPointSizeF(qMax(8.0, radius * 0.8));
        painter.setFont(labelFont);

        const QRectF labelRect(
            position.x() - radius,
            position.y() - radius,
            radius * 2.0,
            radius * 2.0);

        painter.setPen(QPen(Qt::black, 2));
        painter.drawText(labelRect.translated(1.0, 1.0), Qt::AlignCenter, player.number);
        painter.setPen(Qt::white);
        painter.drawText(labelRect, Qt::AlignCenter, player.number);
    }

    const BallSnapshot ball = m_model->ball();
    const QPointF ballPosition = mapToScreen(ball.position);
    const float ballRadius = metersToPixels(ball.radius);

    painter.setBrush(QColor(245, 245, 245));
    painter.setPen(QPen(Qt::black, 1));
    painter.drawEllipse(ballPosition, ballRadius, ballRadius);

}

void SoccerFieldWidget::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);

    constexpr int margin = 14;
    const int x = width() - m_replayButton->width() - margin;
    const int y = margin;
    m_replayButton->move(qMax(0, x), qMax(0, y));
}

QRectF SoccerFieldWidget::orientedFieldRect(float fieldWidth, float fieldHeight) const
{
    if (m_orientation == FieldOrientation::Horizontal) {
        return QRectF(0.0, 0.0, fieldWidth, fieldHeight);
    }
    return QRectF(0.0, 0.0, fieldHeight, fieldWidth);
}

QPointF SoccerFieldWidget::toOrientedPoint(const b2Vec2& worldPoint, float fieldWidth) const
{
    if (m_orientation == FieldOrientation::Horizontal) {
        return QPointF(worldPoint.x, worldPoint.y);
    }
    return QPointF(worldPoint.y, fieldWidth - worldPoint.x);
}

void SoccerFieldWidget::ensureFieldBackground(float fieldWidth, float fieldHeight)
{
    if (!m_fieldBackground.isNull() &&
        m_cachedFieldWidth == fieldWidth &&
        m_cachedFieldHeight == fieldHeight &&
        m_cachedOrientation == m_orientation) {
        // Reuse cached background while dimensions and orientation are unchanged.
        return;
    }

    rebuildFieldBackground(fieldWidth, fieldHeight);
}

void SoccerFieldWidget::rebuildFieldBackground(float fieldWidth, float fieldHeight)
{
    const QRectF fullOrientedRect = orientedFieldRect(fieldWidth, fieldHeight);
    const int widthPx = qMax(1, qRound(fullOrientedRect.width() * m_backgroundPixelsPerMeter));
    const int heightPx = qMax(1, qRound(fullOrientedRect.height() * m_backgroundPixelsPerMeter));

    m_fieldBackground = QPixmap(widthPx, heightPx);
    m_fieldBackground.fill(QColor(37, 125, 56));

    QPainter painter(&m_fieldBackground);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const auto mapOrientedMetersToPixels = [&](const QPointF& orientedPoint) {
        return QPointF(
            (orientedPoint.x() - fullOrientedRect.left()) * m_backgroundPixelsPerMeter,
            (orientedPoint.y() - fullOrientedRect.top()) * m_backgroundPixelsPerMeter);
    };

    const auto mapWorldToPixels = [&](const b2Vec2& worldPoint) {
        return mapOrientedMetersToPixels(toOrientedPoint(worldPoint, fieldWidth));
    };

    // Field markings are rendered once into a full-field pixmap, independent of focus window.
    painter.setPen(QPen(Qt::white, 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(QRectF(0.0, 0.0, widthPx, heightPx));

    const QPointF center = mapWorldToPixels(b2Vec2(fieldWidth * 0.5f, fieldHeight * 0.5f));
    const QPointF centerLineStart = mapWorldToPixels(b2Vec2(fieldWidth * 0.5f, 0.0f));
    const QPointF centerLineEnd = mapWorldToPixels(b2Vec2(fieldWidth * 0.5f, fieldHeight));
    painter.drawLine(centerLineStart, centerLineEnd);
    painter.drawEllipse(center, 9.15f * m_backgroundPixelsPerMeter, 9.15f * m_backgroundPixelsPerMeter);

    const float penaltyBoxDepth = 16.5f;
    const float penaltyBoxWidth = 40.3f;
    const float penaltyTop = (fieldHeight - penaltyBoxWidth) * 0.5f;

    const auto drawWorldRect = [&](float x, float y, float width, float height) {
        const QPointF p1 = mapWorldToPixels(b2Vec2(x, y));
        const QPointF p2 = mapWorldToPixels(b2Vec2(x + width, y + height));
        const qreal left = qMin(p1.x(), p2.x());
        const qreal right = qMax(p1.x(), p2.x());
        const qreal top = qMin(p1.y(), p2.y());
        const qreal bottom = qMax(p1.y(), p2.y());
        painter.drawRect(QRectF(QPointF(left, top), QPointF(right, bottom)));
    };

    drawWorldRect(0.0f, penaltyTop, penaltyBoxDepth, penaltyBoxWidth);
    drawWorldRect(fieldWidth - penaltyBoxDepth, penaltyTop, penaltyBoxDepth, penaltyBoxWidth);

    m_cachedFieldWidth = fieldWidth;
    m_cachedFieldHeight = fieldHeight;
    m_cachedOrientation = m_orientation;
}

QRectF SoccerFieldWidget::clampedNormalizedRegion(const QRectF& normalizedRegion) const
{
    if (!normalizedRegion.isValid() || normalizedRegion.width() <= 0.0 || normalizedRegion.height() <= 0.0) {
        return QRectF(0.0, 0.0, 1.0, 1.0);
    }

    const qreal minX = qMax<qreal>(0.0, normalizedRegion.left());
    const qreal minY = qMax<qreal>(0.0, normalizedRegion.top());
    const qreal maxX = qMin<qreal>(1.0, normalizedRegion.right());
    const qreal maxY = qMin<qreal>(1.0, normalizedRegion.bottom());

    if (maxX <= minX || maxY <= minY) {
        return QRectF(0.0, 0.0, 1.0, 1.0);
    }

    return QRectF(QPointF(minX, minY), QPointF(maxX, maxY));
}