#include "graphicsview.h"
#include "gateitem.h"
#include "wireitem.h"
#include "../logic/gate.h"
#include <QPainter>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include "../logic/inputnode.h"

GraphicsView::GraphicsView(QWidget* parent)
    : QGraphicsView(parent)
{
    setRenderHint(QPainter::Antialiasing);

    setDragMode(QGraphicsView::ScrollHandDrag);

    setViewportUpdateMode(
        QGraphicsView::FullViewportUpdate
        );

    setAcceptDrops(true);
}

void GraphicsView::drawBackground(QPainter* painter,
                                  const QRectF& rect)
{
    const int gridSize = 20;

    painter->setPen(QPen(Qt::lightGray));

    int left =
        int(rect.left()) -
        (int(rect.left()) % gridSize);

    int top =
        int(rect.top()) -
        (int(rect.top()) % gridSize);

    for (int x = left; x < rect.right(); x += gridSize)
        painter->drawLine(x,
                          rect.top(),
                          x,
                          rect.bottom());

    for (int y = top; y < rect.bottom(); y += gridSize)
        painter->drawLine(rect.left(),
                          y,
                          rect.right(),
                          y);
}
void GraphicsView::zoomInView()
{
    scale(1.15, 1.15);
}

void GraphicsView::zoomOutView()
{
    scale(1.0 / 1.15, 1.0 / 1.15);
}
void GraphicsView::wheelEvent(QWheelEvent* event)
{
    event->ignore();
}

static const qreal PIN_RADIUS = 12.0;

GateItem* GraphicsView::gateAtPin(QPointF scenePos,
                                  bool outputPin,
                                  int& inputIndex)
{
    for (QGraphicsItem* item : scene()->items())
    {
        GateItem* g =
            dynamic_cast<GateItem*>(item);

        if (!g)
            continue;

        if (outputPin)
        {
            // OUTPUT nodes cannot start wires
            if (g->getGate()->getType() == GateType::OUTPUT)
                continue;

            if (QLineF(scenePos, g->outputPinPos()).length() < PIN_RADIUS)
            {
                inputIndex = -1;
                return g;
            }
        }
        else
        {
            // INPUT nodes cannot accept wires
            if (g->getGate()->getType() == GateType::INPUT)
                continue;

            for (int i = 0; i < g->getGate()->getRequiredInputs(); i++)
            {
                if (QLineF(scenePos, g->inputPinPos(i)).length() < PIN_RADIUS)
                {
                    inputIndex = i;
                    return g;
                }
            }
        }
    }

    return nullptr;
}

void GraphicsView::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        QPointF sp = mapToScene(event->position().toPoint());

        int dummy = -1;

        GateItem* g =
            gateAtPin(sp, true, dummy);

        if (g)
        {
            setDragMode(QGraphicsView::NoDrag);

            dragFromGate = g;

            tempWire = new WireItem(g, sp);

            scene()->addItem(tempWire);

            return;
        }
    }

    QGraphicsView::mousePressEvent(event);
}

void GraphicsView::mouseMoveEvent(QMouseEvent* event)
{
    if (tempWire)
    {
        tempWire->setEndPoint(mapToScene(event->position().toPoint()));
        scene()->update();

        return;
    }

    QGraphicsView::mouseMoveEvent(event);
}

void GraphicsView::mouseReleaseEvent(QMouseEvent* event)
{
    if (tempWire && dragFromGate)
    {

            QPointF sp = mapToScene(event->position().toPoint());

        int inputIndex = -1;

        GateItem* toGate =
            gateAtPin(sp, false, inputIndex);

        scene()->removeItem(tempWire);

        delete tempWire;
        tempWire = nullptr;

        if (toGate && toGate != dragFromGate)
        {
            emit connectionMade(
                dragFromGate,
                toGate,
                inputIndex
                );
        }

        dragFromGate = nullptr;

        setDragMode(QGraphicsView::ScrollHandDrag);

        return;
    }

    QGraphicsView::mouseReleaseEvent(event);
}

void GraphicsView::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasText())
        event->acceptProposedAction();
}

void GraphicsView::dragMoveEvent(QDragMoveEvent* event)
{
    if (event->mimeData()->hasText())
        event->acceptProposedAction();
}

void GraphicsView::dropEvent(QDropEvent* event)
{
    if (event->mimeData()->hasText())
    {
        emit gateDropped(event->mimeData()->text(),
                         mapToScene(event->position().toPoint()));
        event->acceptProposedAction();
    }
}