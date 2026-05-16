#include "gatepalette.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QDrag>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QApplication>

class GateButton : public QPushButton
{
public:
    GateButton(const QString& text,
               const QString& gateType,
               const QColor& color,
               QWidget* parent = nullptr)
        : QPushButton(text, parent),
        gateKey(gateType)
    {
        setFixedSize(100, 44);

        setStyleSheet(QString(R"(
            QPushButton {
                background: rgb(%1,%2,%3);
                border: 1px solid #555;
                border-radius: 6px;
                font-weight: bold;
                color: black;
            }

            QPushButton:hover {
                border: 2px solid white;
            }
        )")
                          .arg(color.red())
                          .arg(color.green())
                          .arg(color.blue()));
    }

protected:
    void mouseMoveEvent(QMouseEvent* event) override
    {
        if (!(event->buttons() & Qt::LeftButton))
            return;

        QDrag* drag = new QDrag(this);

        QMimeData* mime = new QMimeData();

        mime->setText(gateKey);

        drag->setMimeData(mime);

        QPixmap pix(size());

        render(&pix);

        drag->setPixmap(pix);

        drag->setHotSpot(QPoint(width()/2,
                                height()/2));

        drag->exec(Qt::CopyAction);
    }

private:
    QString gateKey;
};

GatePalette::GatePalette(QWidget* parent)
    : QWidget(parent)
{
    setFixedWidth(130);

    setStyleSheet(
        "background-color: #2b2b2b;"
        );

    QVBoxLayout* layout =
        new QVBoxLayout(this);

    layout->setContentsMargins(
        8,
        8,
        8,
        8
        );

    layout->setSpacing(8);

    QLabel* title =
        new QLabel("Gates", this);

    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "color: white;"
        "font-size: 14px;"
        "font-weight: bold;"
        );

    layout->addWidget(title);

    struct GateInfo
    {
        QString label;
        QString key;
        QColor color;
    };

    const QList<GateInfo> gates = {

    { "AND",    "AND",    QColor(0,   188, 212) },
        { "OR",     "OR",     QColor(76,  175, 80)  },
        { "NOT",    "NOT",    QColor(255, 235, 59)  },

        { "XOR",    "XOR",    QColor(255, 87, 34)   },
        { "XNOR",   "XNOR",   QColor(121, 85, 72)   },

        { "NAND",   "NAND",   QColor(233, 30, 99)   },
        { "NOR",    "NOR",    QColor(63, 81, 181)   },

        { "INPUT",  "INPUT",  QColor(255, 152, 0)   },
    { "OUTPUT", "OUTPUT", QColor(156, 39, 176)  }
};

for (const GateInfo& info : gates)
{
    GateButton* btn =
        new GateButton(
            info.label,
            info.key,
            info.color,
            this
            );

    layout->addWidget(btn);
}

layout->addStretch();
}