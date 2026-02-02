#include "qt_interpreter.hpp"

#include <sstream>
#include <string>
#include <iostream>
#include <cmath>
#include <fstream>

#include <QDebug>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsRectItem>

#include "qgraphics_arc_item.hpp"           
#include "interpreter_semantic_error.hpp"   

QtInterpreter::QtInterpreter(QObject *parent) 
  : QObject(parent) 
{

}

/*
 * AI assistance and AI-generated code utilized for void QtInterpreter::parseAndEvaluate(QString entry);
 * This function takes REPL input as a QString, parses it into an AST, and evaluates it based on the expression type.
 * If the input is a draw form, it loops through each subexpression, evaluates it, and emits a signal to draw the graphical item to the canvas.
 * It handles all supported shape types like points, lines, arcs, rectangles, filled rectangles, and ellipses, converting their values into QGraphics objects.
 * If the input isn't a draw form, it runs a normal evaluation and either displays a graphic or string result based on the return type.
 * AI influenced how the structure separates draw-based rendering from general evaluation, and suggested clear handling for each shape type to avoid duplication.
 * It also guided the use of Qt signals to pass rendered items to the canvas and helped build a consistent structure for converting geometry into visuals.
 * Exception handling is used to catch semantic or general errors and emit clean error messages without crashing the interface.
 * Overall, the function ties together the interpreter, REPL, and canvas in a modular way that supports both visual and non-visual slisp output.
 */


void QtInterpreter::parseAndEvaluate(QString entry) {
    std::istringstream iss(entry.toStdString());

    if (!parse(iss)) {
        emit error("Parse error: " + entry);
        return;
    }

    try {


        handleExpr(ast); 

        Expression result = eval();
        if (result.head.type != NoneType) {
            std::ostringstream oss;
            oss << result;
            emit info(QString::fromStdString(oss.str()));
        }

    } catch (const InterpreterSemanticError &ex) {
        emit error(QString::fromStdString(ex.what()));
    } catch (const std::exception &ex) {
        emit error("Exception: " + QString::fromStdString(ex.what()));
    }
}

/*
 * AI assistance and AI-generated code utilized for void QtInterpreter::handleExpr()
 * This function determines how a given expression should be handled in GUI mode whether it's a draw call, a begin block, or a normal evaluation.
 * If the expression starts with "draw", AI designed the logic to evaluate each subexpression and pass the result to handleSingleShape(),
 * and it also suggested using recursive calls for handling "begin" so nested expressions can be handled properly.
 * For all other cases (including define or math operations), the expression is passed to evalExpression(), just like in the CLI interpreter.
 * AI helped create the helper function handleSingleShape() and guided the structure of this function to keep the logic clean and avoid repeating conditionals.
 * Overall, AI helped make this function modular by offloading drawing and shape processing to dedicated helpers.
 */


void QtInterpreter::handleExpr(const Expression &expr) {
    if (expr.head.type == SymbolType) {
        std::string head = expr.head.value.sym_value;

        if (head == "draw") {
            for (const auto &subExpr : expr.tail) {
                Expression val = evalExpression(subExpr);
                handleSingleShape(val);
            }
        }
        else if (head == "begin") {
            for (const auto &subExpr : expr.tail) {
                handleExpr(subExpr); // recursive
            }
        }
        else {
            // Must evaluate define, set, etc.
            evalExpression(expr);
        }
    } else {
        evalExpression(expr);
    }
}


/*
 * AI assistance and AI-generated code utilized for void QtInterpreter::handleDrawMode()
 * This function is specifically used when entering draw mode, where each subexpression is expected to evaluate to a drawable shape.
 * AI helped simplify the logic by looping over each subexpression, evaluating it using evalExpression(), and sending the result to handleSingleShape().
 * It also helped design the overall flow to reuse existing helpers like handleSingleShape(), rather than duplicating shape-type logic here.
 * AI contributed to the clarity and reuse of helper functions, making this function easy to maintain and consistent with other interpreter modes.
 * The helper function handleSingleShape(), which this function depends on, was also developed through AI assistance.
 */


void QtInterpreter::handleDrawMode(const std::vector<Expression> &tail) {
    for (const auto &subExpr : tail) {
        Expression subVal = evalExpression(subExpr);
        handleSingleShape(subVal);
    }
}

/*
 * AI assistance and AI-generated code utilized for void QtInterpreter::handleSingleShape()
 * This function determines what kind of shape the given expression represents and dispatches it to the corresponding shape handler.
 * AI helped design the switch-case logic to check the type of the Expression and call the appropriate helper like handleArcShape(), handleLineShape(), etc.
 * Each one of those helper functions (handlePointShape, handleLineShape, handleArcShape, handleRectShape, handleFillRectShape, and handleEllipseShape) was also created by AI.
 * AI suggested breaking up the shape handling logic this way to reduce function size and complexity, while keeping each type-specific drawing routine separate.
 * This structure also makes it easier to debug or extend the rendering system in the future without touching unrelated code paths.
 */


void QtInterpreter::handleSingleShape(const Expression &expr) {
    switch (expr.head.type) {
        case PointType:
            handlePointShape(expr);
            break;
        case LineType:
            handleLineShape(expr);
            break;
        case ArcType:
            handleArcShape(expr);
            break;
        case RectType:
            handleRectShape(expr);
            break;
        case FillRectType:
            handleFillRectShape(expr);
            break;
        case EllipseType:
            handleEllipseShape(expr);
            break;
        default:
            handleDefaultShape(expr);
            break;
    }
}

/*
 * AI assistance and AI-generated code utilized for QtInterpreter shape-drawing helper functions
 * These helper functions handle rendering of different graphical Expression types in the slisp interpreter GUI,
 * including Point, Line, Arc, Rect, FillRect, Ellipse, and a default fallback for non-graphical expressions.
 * AI helped design each function to extract the correct values from the Expression's head and construct the corresponding
 * QGraphicsItem objects with proper positioning, dimensions, and visual properties like color and pen styles.
 * The use of std::min and std::fabs for drawing rectangles and ellipses was suggested by AI to ensure coordinates work regardless of input order.
 * AI also helped identify which QGraphicsItem subclass should be used for each shape and how to emit the drawGraphic signal correctly.
 * Structuring each shape handler in its own function reduced size and complexity in handleSingleShape(), helping avoid capacity warnings and improving code readability.
 */

void QtInterpreter::handlePointShape(const Expression &expr) {
    double x = expr.head.value.point_value.x;
    double y = expr.head.value.point_value.y;
    auto *item = new QGraphicsEllipseItem(x - 2, y - 2, 4, 4);
    item->setBrush(Qt::black);
    item->setPen(Qt::NoPen);
    emit drawGraphic(item);
}

void QtInterpreter::handleLineShape(const Expression &expr) {
    auto line = expr.head.value.line_value;
    auto *item = new QGraphicsLineItem(line.first.x, line.first.y, line.second.x, line.second.y);
    item->setPen(QPen(Qt::black));
    emit drawGraphic(item);
}

void QtInterpreter::handleArcShape(const Expression &expr) {
    auto arc = expr.head.value.arc_value;
    auto *item = new QGraphicsArcItem(arc.center.x, arc.center.y,
                                      arc.start.x, arc.start.y, arc.span);
    item->setPen(QPen(Qt::black));
    emit drawGraphic(item);
}

void QtInterpreter::handleRectShape(const Expression &expr) {
    auto r = expr.head.value.rect_value;
    double minX = std::min(r.x1, r.x2);
    double minY = std::min(r.y1, r.y2);
    double w = std::fabs(r.x2 - r.x1);
    double h = std::fabs(r.y2 - r.y1);
    auto *item = new QGraphicsRectItem(minX, minY, w, h);
    item->setPen(QPen(Qt::black));
    emit drawGraphic(item);
}

void QtInterpreter::handleFillRectShape(const Expression &expr) {
    auto r = expr.head.value.fillRect_value.rect;
    double minX = std::min(r.x1, r.x2);
    double minY = std::min(r.y1, r.y2);
    double w = std::fabs(r.x2 - r.x1);
    double h = std::fabs(r.y2 - r.y1);
    int rVal = static_cast<int>(expr.head.value.fillRect_value.r);
    int gVal = static_cast<int>(expr.head.value.fillRect_value.g);
    int bVal = static_cast<int>(expr.head.value.fillRect_value.b);
    auto *item = new QGraphicsRectItem(minX, minY, w, h);
    item->setBrush(QBrush(QColor(rVal, gVal, bVal)));
    item->setPen(Qt::NoPen);
    emit drawGraphic(item);
}

void QtInterpreter::handleEllipseShape(const Expression &expr) {
    auto r = expr.head.value.ellipse_value.rect;
    double minX = std::min(r.x1, r.x2);
    double minY = std::min(r.y1, r.y2);
    double w = std::fabs(r.x2 - r.x1);
    double h = std::fabs(r.y2 - r.y1);
    auto *item = new QGraphicsEllipseItem(minX, minY, w, h);
    item->setPen(QPen(Qt::black));
    emit drawGraphic(item);
}

void QtInterpreter::handleDefaultShape(const Expression &expr) {
    std::ostringstream oss;
    oss << expr;
    emit info(QString::fromStdString(oss.str()));
}


