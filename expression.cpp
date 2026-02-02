#include "expression.hpp"
#include "interpreter_semantic_error.hpp"
#include <cmath>
#include <limits>
#include <sstream>
#include <unordered_set>
#include <cctype>

// trim trailing whitespace from a string
static std::string trim(const std::string &s)
{
    std::size_t end = s.size();
    while (end > 0 && std::isspace(static_cast<unsigned char>(s[end - 1])) != 0)
    {
        --end;
    }
    return s.substr(0, end);
}

// constructor - initializes an expression with a boolean value
Expression::Expression(bool tf)
{
    head.type = BooleanType;
    head.value.bool_value = tf;
}

// constructor - initializes an Expression with a numeric value
Expression::Expression(double num)
{
    head.type = NumberType;
    head.value.num_value = num;
}

// constructor - initializes an expression with a symbolic string
Expression::Expression(const std::string &sym)
{
    head.type = SymbolType;
    head.value.sym_value = sym;
}

/*
 * AI assistance and AI-generated code utilized for Expression graphical constructors – Project 3
 * These constructors were added to support new types like Point, Line, Arc, Rect, FillRect, and Ellipse as required by Project 3.
 * Each constructor takes in structured data (like tuples for coordinates and color) and initializes the correct type and values.
 * AI only helped suggesting the use of std::get for tuple unpacking, which keeps the code readable and compact.
 * The design makes graphical expressions easy to construct and validates input formatting on the front end.
 * These constructors also support downstream functionality like drawing, comparing, and printing expressions in both CLI and GUI modes.
 */
// point constructor
Expression::Expression(std::tuple<double, double> value)
{
    head.type = PointType;
    head.value.point_value.x = std::get<0>(value);
    head.value.point_value.y = std::get<1>(value);
}

// line constructor
Expression::Expression(std::tuple<double, double> start, std::tuple<double, double> end)
{
    head.type = LineType;
    head.value.line_value.first.x = std::get<0>(start);
    head.value.line_value.first.y = std::get<1>(start);
    head.value.line_value.second.x = std::get<0>(end);
    head.value.line_value.second.y = std::get<1>(end);
}

// arc constructor
Expression::Expression(std::tuple<double, double> center,
                       std::tuple<double, double> start,
                       double angle)
{
    head.type = ArcType;
    head.value.arc_value.center.x = std::get<0>(center);
    head.value.arc_value.center.y = std::get<1>(center);
    head.value.arc_value.start.x = std::get<0>(start);
    head.value.arc_value.start.y = std::get<1>(start);
    head.value.arc_value.span = angle;
}

// rect constructor
Expression::Expression(double x1, double y1, double x2, double y2)
{
    head.type = RectType;
    head.value.rect_value.x1 = x1;
    head.value.rect_value.y1 = y1;
    head.value.rect_value.x2 = x2;
    head.value.rect_value.y2 = y2;
}

// fillRect constructor
Expression::Expression(std::tuple<double, double, double, double> rect,
                       double r, double g, double b)
{
    head.type = FillRectType;
    head.value.fillRect_value.rect.x1 = std::get<0>(rect);
    head.value.fillRect_value.rect.y1 = std::get<1>(rect);
    head.value.fillRect_value.rect.x2 = std::get<2>(rect);
    head.value.fillRect_value.rect.y2 = std::get<3>(rect);
    head.value.fillRect_value.r = r;
    head.value.fillRect_value.g = g;
    head.value.fillRect_value.b = b;
}

// ellipse constructor
Expression::Expression(std::tuple<double, double, double, double> rect)
{
    head.type = EllipseType;
    head.value.ellipse_value.rect.x1 = std::get<0>(rect);
    head.value.ellipse_value.rect.y1 = std::get<1>(rect);
    head.value.ellipse_value.rect.x2 = std::get<2>(rect);
    head.value.ellipse_value.rect.y2 = std::get<3>(rect);
}

/*
 * AI assistance and AI-generated code utilized for bool Expression::operator==() – Project 3 Extended Slisp Support
 * This operator compares two Expressions for equality, including all types introduced in Project 3 like Point, Line, Arc, Rect, FillRect, and Ellipse.
 * AI helped restructure this function by breaking out type-specific comparisons into separate helper functions like compareLines() and compareArcs(),
 * which reduced the function size and avoided capacity warnings for function length and complexity.
 * Each graphical type is compared field by field using epsilon-based floating point comparison to handle precision differences,
 * and the main operator function uses a switch statement to delegate to the correct helper based on the Expression type.
 * This approach keeps the logic clear, avoids deep nesting, and makes it easy to debug or extend with new graphical types in the future.
 */
constexpr double EPSILON = 1e-12;

bool Expression::operator==(const Expression &exp) const noexcept
{
    if (head.type != exp.head.type)
    {
        return false;
    }

    switch (head.type)
    {
    case BooleanType:
        return head.value.bool_value == exp.head.value.bool_value;
    case NumberType:
        return std::fabs(head.value.num_value - exp.head.value.num_value) < EPSILON;
    case SymbolType:
        return head.value.sym_value == exp.head.value.sym_value;
    case NoneType:
        return true;
    case PointType:
        return comparePoints(exp);
    case LineType:
        return compareLines(exp);
    case ArcType:
        return compareArcs(exp);
    case RectType:
        return compareRects(exp);
    case FillRectType:
        return compareFillRects(exp);
    case EllipseType:
        return compareEllipses(exp);
    default:
        return false;
    }
}

bool Expression::comparePoints(const Expression &exp) const noexcept
{
    return std::fabs(head.value.point_value.x - exp.head.value.point_value.x) < EPSILON &&
           std::fabs(head.value.point_value.y - exp.head.value.point_value.y) < EPSILON;
}

bool Expression::compareLines(const Expression &exp) const noexcept
{
    const auto &l1 = head.value.line_value;
    const auto &l2 = exp.head.value.line_value;
    return std::fabs(l1.first.x - l2.first.x) < EPSILON &&
           std::fabs(l1.first.y - l2.first.y) < EPSILON &&
           std::fabs(l1.second.x - l2.second.x) < EPSILON &&
           std::fabs(l1.second.y - l2.second.y) < EPSILON;
}

bool Expression::compareArcs(const Expression &exp) const noexcept
{
    const auto &a1 = head.value.arc_value;
    const auto &a2 = exp.head.value.arc_value;
    return std::fabs(a1.center.x - a2.center.x) < EPSILON &&
           std::fabs(a1.center.y - a2.center.y) < EPSILON &&
           std::fabs(a1.start.x - a2.start.x) < EPSILON &&
           std::fabs(a1.start.y - a2.start.y) < EPSILON &&
           std::fabs(a1.span - a2.span) < EPSILON;
}

bool Expression::compareRects(const Expression &exp) const noexcept
{
    const auto &r1 = head.value.rect_value;
    const auto &r2 = exp.head.value.rect_value;
    return std::fabs(r1.x1 - r2.x1) < EPSILON &&
           std::fabs(r1.y1 - r2.y1) < EPSILON &&
           std::fabs(r1.x2 - r2.x2) < EPSILON &&
           std::fabs(r1.y2 - r2.y2) < EPSILON;
}

bool Expression::compareFillRects(const Expression &exp) const noexcept
{
    const auto &f1 = head.value.fillRect_value;
    const auto &f2 = exp.head.value.fillRect_value;
    return std::fabs(f1.rect.x1 - f2.rect.x1) < EPSILON &&
           std::fabs(f1.rect.y1 - f2.rect.y1) < EPSILON &&
           std::fabs(f1.rect.x2 - f2.rect.x2) < EPSILON &&
           std::fabs(f1.rect.y2 - f2.rect.y2) < EPSILON &&
           std::fabs(f1.r - f2.r) < EPSILON &&
           std::fabs(f1.g - f2.g) < EPSILON &&
           std::fabs(f1.b - f2.b) < EPSILON;
}

bool Expression::compareEllipses(const Expression &exp) const noexcept
{
    const auto &e1 = head.value.ellipse_value.rect;
    const auto &e2 = exp.head.value.ellipse_value.rect;
    return std::fabs(e1.x1 - e2.x1) < EPSILON &&
           std::fabs(e1.y1 - e2.y1) < EPSILON &&
           std::fabs(e1.x2 - e2.x2) < EPSILON &&
           std::fabs(e1.y2 - e2.y2) < EPSILON;
}

/*
 * AI assistance and AI-generated code utilized for bool token_to_atom();
 * This function converts a string token into an atom structure by first trimming whitespace
 * and removing any extra closing parentheses. It checks for the Boolean literals "true" and "false"
 * and returns true if found. If the token is exactly an addition or subtraction symbol, we leave it as a symbol.
 * The function then parses the token as a number using std::stod and
 * sets the atom to a numeric type; otherwise, it treats
 * the token as a symbol if it starts with an alphabetic character or underscore.
 * AI added the checks for error handling and token validation, ensuring robust parsing.
 * AI also refined this code in the way it's described above and incorporated the try block.
 * AI helped influence this function by defining it in a structured way, ensuring that all possible token
 * types are accounted for efficiently. It also helped in making the logic clear and readable, handling
 * potential errors smoothly while keeping the function optimized for performance.
 */

bool token_to_atom(const std::string &token, Atom &atom)
{
    // copy and trim
    std::string t = trim(token);

    // remove trailing ) characters if more than one
    while (t.size() > 1 && t.back() == ')')
    {
        t.pop_back();
        t = trim(t);
    }

    if (t == "True")
    {
        atom = {BooleanType, {true, 0, ""}};
        return true;
    }
    if (t == "False")
    {
        atom = {BooleanType, {false, 0, ""}};
        return true;
    }

    // if token is exactly + or - we treat it as a symbol
    if (t == "+" || t == "-")
    {
        return false;
    }

    // try to parse as number
    try
    {
        size_t pos = 0;
        double num = std::stod(t, &pos);
        // only valid if we consumed the entire string
        if (pos == t.size())
        {
            atom = {NumberType, {false, num, ""}};
            return true;
        }
        throw InterpreterSemanticError("Error: Invalid number format.");
    }
    catch (const std::exception &)
    {
        // if not a number, try to parse as symbol
        if (!t.empty() &&
            (std::isalpha(static_cast<unsigned char>(t[0])) != 0 || t[0] == '_'))
        {
            atom = {SymbolType, {false, 0, t}};
            return true;
        }
    }

    return false;
}

/*
 * AI assistance and AI-generated code utilized for bool atom_to_token();
 * AI-generated function for converting an atom into a string representation.
 * This function takes an atom and checks its type, then converts it into a string using an ostringstream.
 * If the atom is a BooleanType, it returns "True" or "False." If its a NumberType, it outputs the numeric value.
 * If its a SymbolType, it simply returns the symbol string.
 * AI wrote this function entirely, and essentially utilized the optimization of ostringstream for efficient string construction.
 * The reason why AI used it because it avoids unnecessary string concatenations, making the function more readable and smaller.
 * The structure is also straightforward, ensuring that each type is handled properly without extra complexity.
 */

std::string atom_to_token(const Atom &atom)
{
    std::ostringstream token;
    if (atom.type == BooleanType)
    {
        token << (atom.value.bool_value ? "True" : "False");
    }
    else if (atom.type == NumberType)
    {
        token << atom.value.num_value;
    }
    else if (atom.type == SymbolType)
    {
        token << atom.value.sym_value;
    }
    return token.str();
}

std::string to_string(const Point &pt)
{
    std::ostringstream oss;
    oss << "Point " << pt.x << " " << pt.y;
    return oss.str();
}

std::string to_string(const Line &ln)
{
    std::ostringstream oss;
    oss << "Line ( " << ln.first.x << " " << ln.first.y << " ) ( "
        << ln.second.x << " " << ln.second.y << " )";
    return oss.str();
}

std::string to_string(const Arc &arc)
{
    std::ostringstream oss;
    oss << "Arc center(" << arc.center.x << " " << arc.center.y << "), start("
        << arc.start.x << " " << arc.start.y << "), span " << arc.span;
    return oss.str();
}

std::string to_string(const Rect &r)
{
    std::ostringstream oss;
    oss << "Rect " << r.x1 << " " << r.y1 << " " << r.x2 << " " << r.y2;
    return oss.str();
}

std::string to_string(const FillRect &fr)
{
    std::ostringstream oss;
    oss << "FillRect [" << fr.rect.x1 << " " << fr.rect.y1
        << " " << fr.rect.x2 << " " << fr.rect.y2 << "] rgb("
        << fr.r << "," << fr.g << "," << fr.b << ")";
    return oss.str();
}

std::string to_string(const Ellipse &e)
{
    std::ostringstream oss;
    oss << "Ellipse ( " << e.rect.x1 << " " << e.rect.y1 << " "
        << e.rect.x2 << " " << e.rect.y2 << " )";
    return oss.str();
}
/*
 * AI assistance and AI-generated code utilized for std::ostream &operator<<() – Project 2 Core Slisp Support
 * This function prints out an Expression in proper slisp style syntax, handling all basic types like booleans, numbers, and symbols.
 * AI helped structure this using a switch-case to handle each Expression type cleanly instead of relying on a long chain of if-else statements.
 * The formatting logic was also improved with help from AI to ensure that special types like BooleanType displayed True/False correctly,
 * and that symbols and numbers were printed exactly as expected in unit tests.
 * This structure made the code easier to read, debug, and ensured proper recursive printing of the tail elements of an expression.
 * AI also helped identify that using a recursive loop at the end (for printing tail sub-expressions) kept the output correctly nested.
 */

/*
 * AI assistance and AI-generated code utilized for std::ostream &operator<<() – Project 3 Extended Slisp Support
 * This function was expanded to support all new graphical types in Project 3, including Point, Line, Arc, Rect, FillRect, and Ellipse.
 * AI recommended breaking out the formatting of these types into separate helper functions like to_string(Point) and to_string(Line),
 * which helped reduce function size and avoid capacity warnings that would’ve been triggered by cramming all logic in one place.
 * These to_string helpers return readable, properly formatted strings for each graphical structure, keeping the output consistent and modular.
 * AI also helped design fallback behavior (like defaulting to "None") and ensured all types are represented in a way that’s clean for debugging.
 * Using helper functions also made it easier to test each graphical type separately without modifying the main output operator logic.
 */

std::ostream &operator<<(std::ostream &out, const Expression &exp)
{
    out << "(";
    switch (exp.head.type)
    {
    case BooleanType:
        out << (exp.head.value.bool_value ? "True" : "False");
        break;
    case NumberType:
        out << exp.head.value.num_value;
        break;
    case SymbolType:
        out << exp.head.value.sym_value;
        break;
    case PointType:
        out << to_string(exp.head.value.point_value);
        break;
    case LineType:
        out << to_string(exp.head.value.line_value);
        break;
    case ArcType:
        out << to_string(exp.head.value.arc_value);
        break;
    case RectType:
        out << to_string(exp.head.value.rect_value);
        break;
    case FillRectType:
        out << to_string(exp.head.value.fillRect_value);
        break;
    case EllipseType:
        out << to_string(exp.head.value.ellipse_value);
        break;
    case NoneType:
    default:
        out << "None";
        break;
    }

    for (const auto &subexp : exp.tail)
    {
        out << " " << subexp;
    }

    out << ")";
    return out;
}
