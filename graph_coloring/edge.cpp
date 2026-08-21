#include "edge.h"
#include "node.h"
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsScene>

Edge::Edge(Node *source, Node *dest, QGraphicsItem *parent)
    : QGraphicsItem(parent), source(source), dest(dest)
{
    source->addEdge(this);
    dest->addEdge(this);
    setZValue(0);
    updatePosition();
}

void Edge::updatePosition()
{
    prepareGeometryChange();
    update();
}

QRectF Edge::boundingRect() const
{
    if (!source || !dest)
        return QRectF();

    QPointF s = source->pos();
    QPointF d = dest->pos();
    qreal x1 = qMin(s.x(), d.x()) - 20;
    qreal y1 = qMin(s.y(), d.y()) - 20;
    qreal x2 = qMax(s.x(), d.x()) + 20;
    qreal y2 = qMax(s.y(), d.y()) + 20;
    return QRectF(x1, y1, x2 - x1, y2 - y1);
}

void Edge::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    if (!source || !dest)
        return;

    QPointF s = source->pos();
    QPointF d = dest->pos();

    painter->setPen(QPen(Qt::black, 2.0, Qt::SolidLine, Qt::RoundCap));
    painter->drawLine(s, d);
}

void Edge::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::RightButton) {
        source->removeEdge(this);
        dest->removeEdge(this);
        if (scene()) {
            scene()->removeItem(this);
        }
        delete this;
        return;
    }
    QGraphicsItem::mousePressEvent(event);
}
