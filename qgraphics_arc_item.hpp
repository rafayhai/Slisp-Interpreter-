#ifndef QGRAPHIC_ARC_ITEM_HPP
#define QGRAPHIC_ARC_ITEM_HPP

#include <QGraphicsEllipseItem>

class QGraphicsArcItem : public QGraphicsEllipseItem {
public:
    //new constructor signature - center coordinates, start point, and span angle 
    QGraphicsArcItem(qreal centerX, qreal centerY, qreal startX, qreal startY, qreal span,
                     QGraphicsItem *parent = nullptr);

    void paint(QPainter *painter, 
               const QStyleOptionGraphicsItem *option, 
               QWidget *widget);

private:
    qreal m_startAngleDeg;
    qreal m_spanAngleDeg;
};

#endif

