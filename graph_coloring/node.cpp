#include "node.h"
#include "edge.h"
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QCursor>

Node::Node(QGraphicsItem *parent)
    : QGraphicsObject(parent), colorNumber(0)
{
    setFlag(QGraphicsItem::ItemIsMovable);
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    setCacheMode(QGraphicsItem::DeviceCoordinateCache);
    setZValue(1);
}

QRectF Node::boundingRect() const
{
    return QRectF(-15, -15, 30, 30);
}

void Node::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    // Жёлтая заливка
    painter->setBrush(Qt::yellow);
    painter->setPen(QPen(Qt::black, 1.5));
    painter->drawEllipse(boundingRect());

    // Если номер цветового класса задан (не 0) – выводим его
    if (colorNumber != 0) {
        painter->setPen(Qt::black);
        painter->setFont(QFont("Arial", 14, QFont::Bold));
        painter->drawText(boundingRect(), Qt::AlignCenter, QString::number(colorNumber));
    }
}

void Node::addEdge(Edge *edge)
{
    edgeList.append(edge);
}

void Node::removeEdge(Edge *edge)
{
    edgeList.removeOne(edge);
}

void Node::setNumber(int num)
{
    colorNumber = num;
    update();
}

// ---------- Перетаскивание ----------
void Node::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragStartPos = event->pos();
        setCursor(QCursor(Qt::ClosedHandCursor));
    }
    QGraphicsObject::mousePressEvent(event);
}

void Node::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        setPos(pos() + (event->pos() - dragStartPos));
        for (Edge *e : edgeList) {
            e->updatePosition();
        }
    }
    QGraphicsObject::mouseMoveEvent(event);
}

void Node::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        setCursor(QCursor(Qt::ArrowCursor));
    }
    QGraphicsObject::mouseReleaseEvent(event);
}
