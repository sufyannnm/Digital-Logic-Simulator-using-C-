#include "gateitem.h"
#include "../logic/gate.h"
#include <QMenu>
#include "../logic/inputnode.h"
#include "../logic/outputnode.h"
#include <QPainter>
#include <QPainterPath>

GateItem::GateItem(Gate* gate)
    : logicGate(gate)
{
    setFlags(ItemIsMovable |
             ItemIsSelectable |
             ItemSendsGeometryChanges);
}

QRectF GateItem::boundingRect() const
{
    return QRectF(0, 0, 110, 70);
}

QPointF GateItem::localInputPinPos(int index) const
{
    if (logicGate->getType() == GateType::OUTPUT)
        return QPointF(0, 35);

    if (logicGate->getRequiredInputs() == 1)
        return QPointF(0, 35);

    return index == 0 ? QPointF(0, 20) : QPointF(0, 50);
}

QPointF GateItem::localOutputPinPos() const
{
    if (logicGate->getType() == GateType::INPUT)
        return QPointF(85, 35);

    return QPointF(105, 35);
}

QPointF GateItem::inputPinPos(int index) const
{
    return mapToScene(localInputPinPos(index));
}

QPointF GateItem::outputPinPos() const
{
    return mapToScene(localOutputPinPos());
}

void GateItem::updatePinPositions()
{
    logicGate->getOutputPin()->scenePos = outputPinPos();

    for (int i = 0; i < logicGate->getRequiredInputs(); i++)
    {
        Pin* p = logicGate->getInputPin(i);
        if (p)
            p->scenePos = inputPinPos(i);
    }
}

QVariant GateItem::itemChange(GraphicsItemChange change,
                              const QVariant& value)
{
    if (change == ItemPositionHasChanged)
        updatePinPositions();

    return QGraphicsItem::itemChange(change, value);
}
void GateItem::contextMenuEvent(QGraphicsSceneContextMenuEvent* event)
{
    // INPUT NODE special menu
    if (logicGate->getType() == GateType::INPUT)
    {
        InputNode* input =
            dynamic_cast<InputNode*>(logicGate);

        if (!input)
            return;

        QMenu menu;

        QAction* set0 =
            menu.addAction("0");

        QAction* set1 =
            menu.addAction("1");

        menu.addSeparator();

        QAction* del =
            menu.addAction("Delete Node");

        QAction* selected =
            menu.exec(event->screenPos());

        if (selected == set0)
        {
            input->setValue(false);
            update();
        }
        else if (selected == set1)
        {
            input->setValue(true);
            update();
        }
        else if (selected == del)
        {
            emit deleteRequested(this);
        }

        return;
    }

    // ALL OTHER GATES:
    // delete immediately on right click
    emit deleteRequested(this);
}
void GateItem::drawInputNode(QPainter* painter)
{
    bool val = logicGate->getOutputPin()->state;

    painter->setBrush(QColor(255, 152, 0)); // orange
    painter->setPen(Qt::black);

    painter->drawRoundedRect(10, 15, 70, 40, 8, 8);

    painter->drawText(
        QRectF(10, 15, 70, 40),
        Qt::AlignCenter,
        val ? "1" : "0"
        );

    painter->setBrush(Qt::black);
    painter->drawEllipse(localOutputPinPos(), 5, 5);
}

void GateItem::drawOutputNode(QPainter* painter)
{
    bool val = logicGate->getOutputPin()->state;

    painter->setBrush(QColor(156, 39, 176)); // purple
    painter->setPen(Qt::black);

    painter->drawRoundedRect(20, 15, 70, 40, 8, 8);

    painter->drawText(
        QRectF(20, 15, 70, 40),
        Qt::AlignCenter,
        val ? "1" : "0"
        );

    painter->setBrush(Qt::black);
    painter->drawEllipse(localInputPinPos(0), 5, 5);
}

// ---------------- MAIN PAINT ----------------

void GateItem::paint(QPainter* painter,
                     const QStyleOptionGraphicsItem*,
                     QWidget*)
{
    painter->setRenderHint(QPainter::Antialiasing);

    switch (logicGate->getType())
    {
    case GateType::AND:
        drawAndGate(painter);
        break;

    case GateType::OR:
        drawOrGate(painter);
        break;

    case GateType::NOT:
        drawNotGate(painter);
        break;

    case GateType::INPUT:
        drawInputNode(painter);
        break;

    case GateType::OUTPUT:
        drawOutputNode(painter);
        break;

    case GateType::XOR:
        drawXorGate(painter);
        break;

    case GateType::XNOR:
        drawXnorGate(painter);
        break;

    case GateType::NAND:
        drawNandGate(painter);
        break;

    case GateType::NOR:
        drawNorGate(painter);
        break;
    }

    bool out = logicGate->getOutputPin()->state;

    painter->setBrush(out ? Qt::green : Qt::red);
    painter->setPen(Qt::black);

    painter->drawEllipse(localOutputPinPos(), 5, 5);
}

// ---------------- AND ----------------

void GateItem::drawAndGate(QPainter* painter)
{
    painter->setBrush(QColor(0, 188, 212));
    painter->setPen(Qt::black);

    painter->drawRect(0, 5, 50, 60);
    painter->drawEllipse(20, 5, 60, 60);

    painter->drawText(QRectF(10, 25, 60, 20),
                      Qt::AlignCenter,
                      "AND");

    painter->setBrush(Qt::black);
    painter->drawEllipse(localInputPinPos(0), 5, 5);
    painter->drawEllipse(localInputPinPos(1), 5, 5);
}

// ---------------- OR ----------------

void GateItem::drawOrGate(QPainter* painter)
{
    painter->setBrush(QColor(76, 175, 80));
    painter->setPen(Qt::black);

    painter->drawRect(0, 5, 50, 60);
    painter->drawEllipse(20, 5, 60, 60);

    painter->drawText(QRectF(10, 25, 60, 20),
                      Qt::AlignCenter,
                      "OR");

    painter->setBrush(Qt::black);
    painter->drawEllipse(localInputPinPos(0), 5, 5);
    painter->drawEllipse(localInputPinPos(1), 5, 5);
}

// ---------------- NOT ----------------

void GateItem::drawNotGate(QPainter* painter)
{
    QPainterPath path;

    path.moveTo(0, 5);
    path.lineTo(0, 65);
    path.lineTo(65, 35);
    path.closeSubpath();

    painter->setBrush(QColor(255, 235, 59));
    painter->setPen(Qt::black);

    painter->drawPath(path);

    painter->setBrush(Qt::white);
    painter->drawEllipse(QPointF(72, 35), 7, 7);

    painter->drawText(QRectF(5, 25, 50, 20),
                      Qt::AlignCenter,
                      "NOT");

    painter->setBrush(Qt::black);
    painter->drawEllipse(localInputPinPos(0), 5, 5);
}

// ---------------- XOR ----------------

void GateItem::drawXorGate(QPainter* painter)
{
    drawOrGate(painter);

    painter->drawText(QRectF(10, 25, 60, 20),
                      Qt::AlignCenter,
                      "XOR");
}

// ---------------- XNOR ----------------

void GateItem::drawXnorGate(QPainter* painter)
{
    drawOrGate(painter);

    painter->drawText(QRectF(10, 25, 60, 20),
                      Qt::AlignCenter,
                      "XNOR");
}

// ---------------- NAND ----------------

void GateItem::drawNandGate(QPainter* painter)
{
    painter->setBrush(QColor(0, 188, 212));
    painter->setPen(Qt::black);

    painter->drawRect(0, 5, 50, 60);
    painter->drawEllipse(20, 5, 60, 60);

    painter->drawText(QRectF(10, 25, 60, 20),
                      Qt::AlignCenter,
                      "NAND");

    painter->setBrush(Qt::black);
    painter->drawEllipse(localInputPinPos(0), 5, 5);
    painter->drawEllipse(localInputPinPos(1), 5, 5);

    painter->setBrush(Qt::white);
    painter->drawEllipse(QPointF(72, 35), 8, 8);
}

// ---------------- NOR ----------------

void GateItem::drawNorGate(QPainter* painter)
{
    drawOrGate(painter);

    painter->drawText(QRectF(10, 25, 60, 20),
                      Qt::AlignCenter,
                      "NOR");
}