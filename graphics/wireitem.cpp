#include "wireitem.h"
#include "gateitem.h"
#include "../logic/gate.h"

#include <QPainter>
#include <QPainterPath>
#include <QMenu>

WireItem::WireItem(GateItem* from,
                   GateItem* to,
                   int toInputIndex)
    : fromGate(from),
    toGate(to),
    inputIndex(toInputIndex),
    temporary(false)
{
    setZValue(-1);

    setAcceptHoverEvents(true);

    updatePositions();
}

WireItem::WireItem(GateItem* from,
                   QPointF endPoint)
    : fromGate(from),
    temporary(true),
    endPt(endPoint)
{
    setZValue(-1);

    setAcceptHoverEvents(true);

    startPt = from->outputPinPos();
}

void WireItem::setEndPoint(QPointF pt)
{
    prepareGeometryChange();
    endPt = pt;
}

void WireItem::updatePositions()
{
    prepareGeometryChange();

    if (fromGate)
        startPt = fromGate->outputPinPos();

    if (toGate)
        endPt = toGate->inputPinPos(inputIndex);
}

QRectF WireItem::boundingRect() const
{
    qreal minX = qMin(startPt.x(), endPt.x()) - 5;
    qreal minY = qMin(startPt.y(), endPt.y()) - 5;

    qreal maxX = qMax(startPt.x(), endPt.x()) + 5;
    qreal maxY = qMax(startPt.y(), endPt.y()) + 5;

    return QRectF(QPointF(minX, minY),
                  QPointF(maxX, maxY));
}

void WireItem::paint(QPainter* painter,
                     const QStyleOptionGraphicsItem*,
                     QWidget*)
{
    bool signal =
        fromGate
            ? fromGate->getGate()->getOutputPin()->state
            : false;

    QPen pen(signal ? Qt::green : Qt::darkGray, 2);

    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);

    QPainterPath path;

    path.moveTo(startPt);

    qreal dx = (endPt.x() - startPt.x()) * 0.5;

    path.cubicTo(startPt + QPointF(dx, 0),
                 endPt   - QPointF(dx, 0),
                 endPt);

    painter->drawPath(path);
}

void WireItem::contextMenuEvent(
    QGraphicsSceneContextMenuEvent* event)
{
    Q_UNUSED(event);

    emit deleteRequested(this);
}