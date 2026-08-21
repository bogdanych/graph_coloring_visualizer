#ifndef EDGE_H
#define EDGE_H

#include <QGraphicsItem>

class Node;

class Edge : public QGraphicsItem
{
private:
    Node *source;
    Node *dest;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

public:
    Edge(Node *source, Node *dest, QGraphicsItem *parent = nullptr);
    void updatePosition();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    Node* get_source() const {
        return source;
    }
    Node* get_dest() const {
        return dest;
    }
};

#endif
