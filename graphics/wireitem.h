#ifndef WIREITEM_H
#define WIREITEM_H
#include <QGraphicsSceneContextMenuEvent>
#include <QGraphicsItem>
#include <QPointF>
#include <QMenu>
class GateItem;
class WireItem : public QObject, public QGraphicsItem
{
    Q_OBJECT

public:
    WireItem(GateItem* from, GateItem* to, int toInputIndex);
    WireItem(GateItem* from, QPointF endPoint);

    void setEndPoint(QPointF pt);
    void updatePositions();

    QRectF boundingRect() const override;

    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem*,
               QWidget*) override;

    GateItem* getFromGate() const { return fromGate; }
    GateItem* getToGate() const { return toGate; }
    int getInputIndex() const { return inputIndex; }
signals:
    void deleteRequested(WireItem* wire);

protected:
    void contextMenuEvent(QGraphicsSceneContextMenuEvent* event) override;

private:
    GateItem* fromGate   = nullptr;
    GateItem* toGate     = nullptr;
    int       inputIndex = 0;
    bool      temporary  = false;

    QPointF startPt;
    QPointF endPt;
};
#endif