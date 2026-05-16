#pragma once

#include <QMainWindow>
#include <QGraphicsScene>
#include <vector>
#include <QPointF>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class GraphicsView;
class GatePalette;
class GateItem;
class WireItem;
class Simulator;

struct Connection;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onDeleteGate(GateItem* gate);
    void onDeleteWire(WireItem* wire);

    void onClear();

    void onConnectionMade(GateItem* from,
                          GateItem* to,
                          int inputIndex);

    void onGateDropped(const QString& gateType,
                       QPointF scenePos);

    void onSimulate();

private:
    Ui::MainWindow* ui = nullptr;

    QGraphicsScene* scene = nullptr;
    GraphicsView*   view = nullptr;
    GatePalette*    palette = nullptr;
    Simulator*      simulator = nullptr;

    std::vector<GateItem*> gateItems;
    std::vector<WireItem*> wires;
    std::vector<Connection> connections;

    GateItem* createGate(const QString& type,
                         QPointF pos);
};