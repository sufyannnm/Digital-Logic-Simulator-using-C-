#ifndef GATEITEM_H
#define GATEITEM_H

#include <QObject>
#include <QGraphicsItem>
#include <QGraphicsSceneContextMenuEvent>
#include <QPointF>
#include <QPainter>

class Gate;

class GateItem : public QObject, public QGraphicsItem
{
    Q_OBJECT

public:
    GateItem(Gate* gate);

    QRectF boundingRect() const override;

    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

    QPointF outputPinPos() const;
    QPointF inputPinPos(int index) const;

    Gate* getGate() const
    {
        return logicGate;
    }

signals:
    void deleteRequested(GateItem* gate);

protected:
    QVariant itemChange(GraphicsItemChange change,
                        const QVariant& value) override;

    void contextMenuEvent(
        QGraphicsSceneContextMenuEvent* event) override;

private:
    Gate* logicGate;

    void drawAndGate(QPainter* painter);
    void drawOrGate(QPainter* painter);
    void drawNotGate(QPainter* painter);

    void drawInputNode(QPainter* painter);
    void drawOutputNode(QPainter* painter);

    void drawXorGate(QPainter* painter);
    void drawXnorGate(QPainter* painter);
    void drawNandGate(QPainter* painter);
    void drawNorGate(QPainter* painter);

    QPointF localOutputPinPos() const;
    QPointF localInputPinPos(int index) const;

    void updatePinPositions();
};

#endif