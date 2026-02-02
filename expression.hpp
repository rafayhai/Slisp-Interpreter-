#ifndef TYPES_HPP
#define TYPES_HPP

// system includes
#include <string>
#include <vector>
#include <tuple>
#include <cmath>
#include <limits>

// A Type is a literal boolean, literal number, or symbol
enum Type {
    NoneType, BooleanType, NumberType, ListType, SymbolType,
    PointType, LineType, ArcType, RectType, FillRectType, EllipseType
};

// A Boolean is a C++ bool
typedef bool Boolean;

// A Number is a C++ double
typedef double Number;

// A Symbol is a string
typedef std::string Symbol;

// A Point is two Numbers
struct Point {
    Number x;
    Number y;

    bool operator==(const Point &p) const {
        return (fabs(x - p.x) < std::numeric_limits<double>::epsilon()) &&
               (fabs(y - p.y) < std::numeric_limits<double>::epsilon());
    }

    bool operator!=(const Point &p) const {
        return !(*this == p);
    }
};

// A Line is two Points
struct Line {
    Point first;
    Point second;
};

// An Arc is a center and start point and a span angle in radians
struct Arc {
    Point center;
    Point start;
    Number span;
};

struct Rect {
    Number x1;
    Number y1;
    Number x2;
    Number y2;
};

struct FillRect {
    Rect rect;
    Number r;
    Number g;
    Number b;
};

struct Ellipse {
    Rect rect;
};

// A Value is a boolean, number, or symbol
struct Value {
    Boolean bool_value;
    Number num_value;
    Symbol sym_value;
    Point point_value;
    Line line_value;
    Arc arc_value;
    Rect rect_value;
    FillRect fillRect_value;
    Ellipse ellipse_value;
};

// An Atom has a type and value
struct Atom {
    Type type;
    Value value;
};

struct Expression {
    Atom head;
    std::vector<Expression> tail;

    Expression() {
        head.type = NoneType;
    };

    Expression(const Atom &atom) : head(atom) {};

    Expression(bool tf);

    Expression(double num);

    Expression(const std::string &sym);

    
    Expression(std::tuple<double, double> value);


    Expression(std::tuple<double, double> start,
               std::tuple<double, double> end);


    Expression(std::tuple<double, double> center,
               std::tuple<double, double> start,
               double angle);

    Expression(double x1, double y1, double x2, double y2);


    Expression(std::tuple<double, double, double, double> rect, double r, double g, double b);


    Expression(std::tuple<double, double, double, double> rect);

    bool operator==(const Expression &exp) const noexcept;

bool comparePoints(const Expression &exp) const noexcept;
bool compareLines(const Expression &exp) const noexcept;
bool compareArcs(const Expression &exp) const noexcept;
bool compareRects(const Expression &exp) const noexcept;
bool compareFillRects(const Expression &exp) const noexcept;
bool compareEllipses(const Expression &exp) const noexcept;
};


typedef Expression (*Procedure)(const std::vector<Atom> &args);

std::ostream &operator<<(std::ostream &out, const Expression &exp);

bool token_to_atom(const std::string &token, Atom &atom);

//new helper functions
std::string to_string(const Point &pt);
std::string to_string(const Line &ln);
std::string to_string(const Arc &arc);
std::string to_string(const Rect &r);
std::string to_string(const FillRect &fr);
std::string to_string(const Ellipse &e);


#endif

