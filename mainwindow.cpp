#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logic/inputnode.h"
#include "logic/outputnode.h"
#include "graphics/graphicsview.h"
#include "graphics/gatepalette.h"
#include "graphics/gateitem.h"
#include "graphics/wireitem.h"
#include <algorithm>
#include "logic/andgate.h"
#include "logic/orgate.h"
#include "logic/notgate.h"
#include "logic/simulator.h"
#include "logic/connection.h"
#include "logic/xorgate.h"
#include "logic/xnorgate.h"
#include "logic/nandgate.h"
#include "logic/norgate.h"
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Digital Logic Simulator");

    resize(1200, 800);

    simulator = new Simulator();

    scene = new QGraphicsScene(this);

    scene->setSceneRect(
        -5000,
        -5000,
        10000,
        10000
        );

    view = new GraphicsView(this);
    view->setScene(scene);

    palette = new GatePalette(this);
    QPushButton* zoomInBtn =
        new QPushButton("➕ Zoom In", this);

    QPushButton* zoomOutBtn =
        new QPushButton("➖ Zoom Out", this);
    QPushButton* clearBtn = new QPushButton("Clear", this);
    QPushButton* simBtn = new QPushButton("▶  Simulate", this);

    simBtn->setFixedHeight(36);

    simBtn->setStyleSheet(R"(
        QPushButton {
            background: #0078d4;
            color: white;
            border: none;
            border-radius: 4px;
            font-size: 13px;
            font-weight: bold;
        }

        QPushButton:hover {
            background: #106ebe;
        }

        QPushButton:pressed {
            background: #005a9e;
        }
    )");

    QWidget* leftPanel = new QWidget(this);

    QVBoxLayout* leftLayout =
        new QVBoxLayout(leftPanel);

    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(6);
    leftLayout->addWidget(palette);

    leftLayout->addWidget(zoomInBtn);
    leftLayout->addWidget(zoomOutBtn);

    leftLayout->addWidget(clearBtn);
    leftLayout->addWidget(simBtn);


    QWidget* central = new QWidget(this);

    QHBoxLayout* rootLayout =
        new QHBoxLayout(central);

    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    rootLayout->addWidget(leftPanel);
    rootLayout->addWidget(view, 1);

    setCentralWidget(central);

    connect(view,
            &GraphicsView::connectionMade,
            this,
            &MainWindow::onConnectionMade);

    connect(view,
            &GraphicsView::gateDropped,
            this,
            &MainWindow::onGateDropped);

    connect(simBtn,
            &QPushButton::clicked,
            this,
            &MainWindow::onSimulate);
    connect(clearBtn, &QPushButton::clicked,
            this, &MainWindow::onClear);
    connect(zoomInBtn,
            &QPushButton::clicked,
            view,
            &GraphicsView::zoomInView);

    connect(zoomOutBtn,
            &QPushButton::clicked,
            view,
            &GraphicsView::zoomOutView);
}
MainWindow::~MainWindow()
{
    delete ui;
}

GateItem* MainWindow::createGate(const QString& type,
                                 QPointF pos)
{
    Gate* logic = nullptr;

    if      (type == "AND")   logic = new AndGate();
    else if (type == "OR")    logic = new OrGate();
    else if (type == "NOT")   logic = new NotGate();
    else if (type == "INPUT") logic = new InputNode();
    else if (type == "OUTPUT")logic = new OutputNode();
    else if (type == "XOR") logic = new XorGate();
    else if (type == "XNOR") logic = new XnorGate();
    else if (type == "NAND") logic = new NandGate();
    else if (type == "NOR") logic = new NorGate();
    else
        return nullptr;

    GateItem* item = new GateItem(logic);

    connect(item, &GateItem::deleteRequested,
            this, &MainWindow::onDeleteGate);

    item->setPos(pos);

    scene->addItem(item);

    simulator->addGate(logic);

    gateItems.push_back(item);

    return item;
}

void MainWindow::onGateDropped(const QString& gateType,
                               QPointF scenePos)
{
    createGate(gateType, scenePos);
}
void MainWindow::onDeleteWire(WireItem* wire)
{
    Gate* from = wire->getFromGate()->getGate();
    Gate* to   = wire->getToGate()->getGate();
    int input  = wire->getInputIndex();

    to->connectInput(input, nullptr);

    connections.erase(
        std::remove_if(
            connections.begin(),
            connections.end(),
            [&](const Connection& c)
            {
                return c.fromGate == from &&
                       c.toGate == to &&
                       c.toInputIndex == input;
            }),
        connections.end()
        );

    wires.erase(
        std::remove(wires.begin(), wires.end(), wire),
        wires.end()
        );

    scene->removeItem(wire);
    delete wire;

    scene->update();
}
void MainWindow::onDeleteGate(GateItem* gate)
{
    // Remove all connected wires first
    auto it = wires.begin();

    while (it != wires.end())
    {
        WireItem* wire = *it;

        if (wire->getFromGate() == gate ||
            wire->getToGate() == gate)
        {
            scene->removeItem(wire);

            delete wire;

            it = wires.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // Remove logic connections
    connections.erase(
        std::remove_if(
            connections.begin(),
            connections.end(),
            [&](const Connection& c)
            {
                return c.fromGate == gate->getGate() ||
                       c.toGate   == gate->getGate();
            }),
        connections.end()
        );

    // Remove gate from simulator
    gateItems.erase(
        std::remove(gateItems.begin(),
                    gateItems.end(),
                    gate),
        gateItems.end()
        );

    scene->removeItem(gate);

    delete gate;

    scene->update();
}
void MainWindow::onConnectionMade(GateItem* from,
                                  GateItem* to,
                                  int inputIndex)
{
    Connection c
        {
            from->getGate(),
            to->getGate(),
            inputIndex
        };

    c.apply();

    connections.push_back(c);

    WireItem* wire =
        new WireItem(from,
                     to,
                     inputIndex);
    connect(wire, &WireItem::deleteRequested,
            this, &MainWindow::onDeleteWire);

    scene->addItem(wire);

    wires.push_back(wire);
}
void MainWindow::onClear()
{
    scene->clear();

    gateItems.clear();
    wires.clear();
    connections.clear();

    delete simulator;
    simulator = new Simulator();

    scene->update();
}
void MainWindow::onSimulate()
{
    simulator->simulate();

    for (WireItem* w : wires)
        w->updatePositions();

    scene->update();
}