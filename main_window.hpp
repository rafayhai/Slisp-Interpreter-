#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP

#include <QWidget>
#include <string>
#include "interpreter.hpp"
#include "qt_interpreter.hpp"

class MessageWidget;
class CanvasWidget;
class REPLWidget;

class MainWindow : public QWidget {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    MainWindow(std::string filename, QWidget *parent = nullptr);

protected slots:
    void handleLineEntered(const QString &entry);

private:
    QtInterpreter *qtInterp;
    MessageWidget *messageWidget;
    CanvasWidget  *canvasWidget;
    REPLWidget    *replWidget;
};

#endif
