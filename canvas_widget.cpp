#include "canvas_widget.hpp"

#include <QWidget>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPainter>
#include <QLayout>
#include <QVBoxLayout>

/*
 * AI assistance and AI-generated code utilized for CanvasWidget::CanvasWidget(QWidget *parent)
 * This constructor sets up the CanvasWidget by creating a QGraphicsScene to hold drawable items and a QGraphicsView to display them.
 * AI suggested enabling QPainter::Antialiasing to improve visual quality, especially for rendering smooth arcs and curves.
 * It also helped structure the layout by embedding the view inside a QVBoxLayout so it resizes cleanly with the widget.
 * Scrollbars are disabled for a cleaner interface since the canvas is automatically scaled to fit its contents.
 * AI also contributed to initializing the scene with a white background and linking all components to the parent widget for proper memory management.
 * The final setup gives a clean and flexible drawing canvas that integrates seamlessly with the rest of the GUI.
 */

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent)
{
    // create the QGraphicsScene and assign this widget as its parent
    scene = new QGraphicsScene(this);
    scene->setBackgroundBrush(QBrush(Qt::white));

    // create the QGraphicsView, set its scene, and assign this widget as its parent
    view = new QGraphicsView(scene, this);

    // enable antialiasing so small arcs render without gaps
    view->setRenderHint(QPainter::Antialiasing, true);

    // disable scroll bars for a clean display
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // set up a vertical layout and add the QGraphicsView to it
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    setLayout(layout);
}

/*
 * AI assistance and AI-generated code utilized for void CanvasWidget::addGraphic(QGraphicsItem *item);
 * This function adds a new graphics item to the scene and forces the view to repaint.
 * It’s meant to be called by other modules when they want to draw something.
 * The call to update() ensures the new item actually shows up right away.
 * AI influenced the use of scene->addItem and pointed out the need for viewport updates to avoid visual glitches.
 * This keeps the rendering process simple and modular so the canvas can respond to drawing commands as needed.
 */
void CanvasWidget::addGraphic(QGraphicsItem *item)
{
    // Add the new item then force the view to repaint immediately
    scene->addItem(item);
    view->viewport()->update();
}

void CanvasWidget::clearScene()
{
    // Remove all items and refresh the view
    scene->clear();
    view->viewport()->update();
}
/*
 * AI assistance and AI-generated code utilized for void CanvasWidget::resizeEvent()
 * This function handles what happens when the canvas is resized by the user or the window manager.
 * AI helped structure the logic to use fitInView() to re-scale the scene so all drawn elements remain visible and proportionate after a resize.
 * Since Qt’s default coordinate system has positive Y going down, AI also suggested applying a scale(1, -1) transform to flip the view,
 * so that SLISP’s coordinate system matches the Cartesian system where positive Y goes up.
 * This design keeps visual consistency between CLI and GUI modes and ensures accurate rendering of shapes.
 */

void CanvasWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    // whenever we get a real resize, re‑fit the entire scene into the view
    view->fitInView(scene->itemsBoundingRect(), Qt::KeepAspectRatio);
    // flip Y so SLISP’s positive Y is “up” on screen
    view->scale(1, -1);
}
/*
 * AI assistance and AI-generated code utilized for void CanvasWidget::showEvent()
 * This function is called when the widget is first shown on screen, and it prepares the view for initial rendering.
 * AI recommended calling fitInView() to scale the scene to match the widget size and then flipping the Y-axis using scale(1, -1),
 * since fitInView resets any existing transformations.
 * This ensures that the coordinate system is always set up correctly the first time the canvas appears, preventing flipped or misplaced graphics.
 * The logic mirrors resizeEvent to maintain consistent behavior during initialization and resizing.
 */

void CanvasWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    // now that the view has its proper, on‑screen size, scale to fit:
    view->fitInView(scene->itemsBoundingRect(), Qt::KeepAspectRatio);
    // flip Y again
    view->scale(1, -1);
}
