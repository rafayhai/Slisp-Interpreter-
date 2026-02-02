#ifndef QT_INTERPRETER_HPP
#define QT_INTERPRETER_HPP

#include <string>

#include <QObject>
#include <QString>
#include <QGraphicsItem>

#include "interpreter.hpp"

class QtInterpreter : public QObject, private Interpreter {
Q_OBJECT

public:

    QtInterpreter(QObject *parent = nullptr);

signals:

    void drawGraphic(QGraphicsItem *item);

    void info(QString message);

    void error(QString message);


public slots:

    void parseAndEvaluate(QString entry);
    void handleDrawMode(const std::vector<Expression> &tail);
    void handleSingleShape(const Expression &expr);
    void handlePointShape(const Expression &expr);
    void handleLineShape(const Expression &expr);
    void handleArcShape(const Expression &expr);
    void handleRectShape(const Expression &expr);
    void handleFillRectShape(const Expression &expr);
    void handleEllipseShape(const Expression &expr);
    void handleDefaultShape(const Expression &expr);
    void handleExpr(const Expression &expr);



protected:
    using Interpreter::ast; 
    using Interpreter::evalExpression;
};

#endif
