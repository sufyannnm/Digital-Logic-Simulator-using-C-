#ifndef GRAPHICSVIEW_H
#define GRAPHICSVIEW_H

#include <QGraphicsView>
#include <QPointF>

class GateItem;
class WireItem;

class GraphicsView : public QGraphicsView
{
    Q_OBJECT

public:
    GraphicsView(QWidget* parent = nullptr);
    void zoomInView();
    void zoomOutView();
signals:
    void connectionMade(GateItem* from,
                        GateItem* to,
                        int inputIndex);

    void gateDropped(const QString& gateType,
                     QPointF scenePos);

protected:
    void drawBackground(QPainter* painter,
                        const QRectF& rect) override;

    void wheelEvent(QWheelEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    GateItem* dragFromGate = nullptr;
    WireItem* tempWire     = nullptr;

    GateItem* gateAtPin(QPointF scenePos,
                        bool outputPin,
                        int& inputIndex);
};

#endif