#ifndef NODE_H
#define NODE_H

#include <QGraphicsObject>
#include <QList>

class Edge;

class Node : public QGraphicsObject
{
    Q_OBJECT
public:
    Node(QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void addEdge(Edge *edge);
    void removeEdge(Edge *edge);
    void setNumber(int num);               // устанавливает номер цвета
    int getNumber() const { return colorNumber; } // геттер

    const QList<Edge*>& edges() const { return edgeList; }

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QList<Edge*> edgeList;
    int colorNumber;        // номер цветового класса (0 = не задан)
    QPointF dragStartPos;
};

#endif
