#ifndef CANVAS_WIDGET_HPP
#define CANVAS_WIDGET_HPP

#include <QWidget>

class QGraphicsItem;

class QGraphicsScene;

class QGraphicsView;

class CanvasWidget : public QWidget {
Q_OBJECT

public:

    CanvasWidget(QWidget *parent = nullptr);

    void addGraphic(QGraphicsItem *item);
    void clearScene();
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;


private:

    QGraphicsScene *scene;
    //new
    QGraphicsView *view;
    
};

#endif
