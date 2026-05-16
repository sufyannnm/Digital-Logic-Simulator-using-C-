#ifndef GATEPALETTE_H
#define GATEPALETTE_H

#include <QWidget>
#include <QListWidget>

class GatePalette : public QWidget
{
    Q_OBJECT

public:
    explicit GatePalette(QWidget* parent = nullptr);

private:
    QListWidget* listWidget;

    void setupItems();
};

#endif