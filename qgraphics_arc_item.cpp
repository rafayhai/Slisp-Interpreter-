#include "qgraphics_arc_item.hpp"

#include <cmath>
#include <QDebug>
#include <QPainter>
constexpr int NUM = 16;
constexpr double RAD_TO_DEG = 180.0 / M_PI;

/*
 * AI assistance and AI-generated code utilized for QGraphicsArcItem::QGraphicsArcItem(...);
 * This constructor creates a custom arc item by extending QGraphicsEllipseItem and calculating its shape based on a center point, a start point, and a span angle.
 * The radius is computed from the distance between the center and the start point, and that radius is used to define the bounding box of the arc.
 * The start angle is calculated using atan2 to account for direction and quadrant, then converted from radians to degrees.
 * The span is also converted from radians to degrees to match Qt’s internal representation.
 * AI helped design this constructor by aligning the math with Qt’s rendering expectations and suggesting a clean conversion strategy.
 * The setup ensures the arc is accurately drawn in the scene with correct angles and bounds based on user input.
 * Overall, this function uses clear geometry.
 */

QGraphicsArcItem::QGraphicsArcItem(qreal centerX, qreal centerY, qreal startX, qreal startY, qreal span,
                                   QGraphicsItem *parent)
  : QGraphicsEllipseItem(parent)
{
    //computing the radius as the distance from the center to the start point
    qreal dx = startX - centerX;
    qreal dy = centerY - startY;
    qreal radius = std::sqrt(dx * dx + dy * dy);
    
    //setting the bounding rectangle of the ellipse
    setRect(centerX - radius, centerY - radius, 2 * radius, 2 * radius);
    

    //compute the start angle (in degrees) using atan2
    m_startAngleDeg = std::atan2(dy, dx) * RAD_TO_DEG;
    
    //computing the span angle from radians to degrees
    m_spanAngleDeg = span * RAD_TO_DEG;
}


/*
 * AI assistance and AI-generated code utilized for void QGraphicsArcItem::paint
 * This function overrides the default paint method to draw only an arc segment, using QPainter system.
 * The painter gets the ellipse bounds and then draws an arc using angles scaled to Qt’s expected unit of 1/16 degrees.
 * The current pen and brush are reused to preserve any style set externally, which keeps the rendering flexible.
 * AI influenced this structure by recommending clean separation of logic (angle math in constructor and drawing here) and proper scaling of angles.
 * This setup gives predictable drawing behavior and supports consistent rendering for testing and custom visuals.
 */

void QGraphicsArcItem::paint(QPainter *painter, 
                             const QStyleOptionGraphicsItem *option, 
                             QWidget *widget)
{
    //using the existing pen and brush set on this QGraphicsEllipseItem
    painter->setPen(pen());
    painter->setBrush(brush());

    //getting the bounding rectangle of the ellipse
    QRectF arcRect = rect();

    //converting angles to 1/16th degrees
    qreal startAngle = m_startAngleDeg * NUM;
    qreal spanAngle  = m_spanAngleDeg  * NUM;
    int startAngle16 = static_cast<int>(std::round(startAngle));
    int spanAngle16  = static_cast<int>(std::round(spanAngle));

    //draw the arc on the ellipse
    painter->drawArc(arcRect, startAngle16, spanAngle16);
}
