#include "environment.hpp"
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <unordered_set>
#include <iostream>
#include "interpreter_semantic_error.hpp"
constexpr int COLOR_CHANNEL_MAX = 255;
namespace
{

    namespace
    {
        const double kDefaultTolerance = 1e-12;
        bool almost_equal(double num1, double num2, double tolerance = kDefaultTolerance)
        {
            return std::fabs(num1 - num2) < tolerance;
        }
    }

}

void Environment::defineConstants()
{
    envmap["pi"] = {ExpressionType, Expression(std::atan2(0, -1)), nullptr};
    envmap["True"] = {ExpressionType, Expression(true), nullptr};
    envmap["False"] = {ExpressionType, Expression(false), nullptr};
}

/*
 * AI assistance and AI-generated code utilized for Environment::defineArithmeticOps()
 * This function sets up the core arithmetic operators and stores them in the environment map for evaluation during runtime.
 * AI helped restructure the original function, which exceeded the recommended size limit, by moving each operator’s logic into its own helper function.
 * These helpers—buildAddProc, buildSubtractProc, buildMultiplyProc, and buildDivideProc—return lambdas that implement the behavior for each operator,
 * including argument validation, numeric type checking, and proper error handling.
 * This change not only reduced the function’s size to avoid capacity warnings, but also improved readability and made each operator easier to test and manage separately.
 * The AI-guided modular design keeps the environment clean and scalable as more built-in procedures are added.
 */

void Environment::defineArithmeticOps()
{
    envmap["+"] = {ProcedureType, {}, buildAddProc()};
    envmap["-"] = {ProcedureType, {}, buildSubtractProc()};
    envmap["*"] = {ProcedureType, {}, buildMultiplyProc()};
    envmap["/"] = {ProcedureType, {}, buildDivideProc()};
}

std::function<Expression(const std::vector<Expression>&)> Environment::buildAddProc() {
    return [](const std::vector<Expression> &args)
    {
        double sum = 0;
        for (const auto &arg : args)
        {
            if (arg.head.type != NumberType)
            {
                throw InterpreterSemanticError("Error: Invalid argument to +");
            }
            sum += arg.head.value.num_value;
        }
        return Expression(sum);
    };
}

std::function<Expression(const std::vector<Expression>&)> Environment::buildSubtractProc() {
    return [](const std::vector<Expression> &args)
    {
        if (args.empty() || args.size() > 2)
        {
            throw InterpreterSemanticError("Error: - requires 1 or 2 arguments");
        }
        for (const auto &arg : args)
        {
            if (arg.head.type != NumberType)
            {
                throw InterpreterSemanticError("Error: Invalid argument to -");
            }
        }
        if (args.size() == 1)
        {
            return Expression(-args[0].head.value.num_value);
        }
        return Expression(args[0].head.value.num_value - args[1].head.value.num_value);
    };
}

std::function<Expression(const std::vector<Expression>&)> Environment::buildMultiplyProc() {
    return [](const std::vector<Expression> &args)
    {
        double product = 1;
        for (const auto &arg : args)
        {
            if (arg.head.type != NumberType)
            {
                throw InterpreterSemanticError("Error: Invalid argument to *");
            }
            product *= arg.head.value.num_value;
        }
        return Expression(product);
    };
}

std::function<Expression(const std::vector<Expression>&)> Environment::buildDivideProc() {
    return [](const std::vector<Expression> &args)
    {
        if (args.size() != 2)
        {
            throw InterpreterSemanticError("Error: / requires 2 arguments");
        }
        for (const auto &arg : args)
        {
            if (arg.head.type != NumberType)
            {
                throw InterpreterSemanticError("Error: Invalid argument to /");
            }
        }
        if (args[1].head.value.num_value == 0)
        {
            throw InterpreterSemanticError("Error: Division by zero");
        }
        return Expression(args[0].head.value.num_value / args[1].head.value.num_value);
    };
}



void Environment::defineLogicalOps()
{
    envmap["not"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                     {
                         if (args.size() != 1 || args[0].head.type != BooleanType)
                         {
                             throw InterpreterSemanticError("Error: 'not' requires 1 boolean argument");
                         }
                         return Expression(!args[0].head.value.bool_value);
                     }};

    envmap["and"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                     {
                         for (const auto &arg : args)
                         {
                             if (arg.head.type != BooleanType)
                             {
                                 throw InterpreterSemanticError("Error: 'and' requires boolean arguments");
                             }
                             if (!arg.head.value.bool_value)
                             {
                                 return Expression(false);
                             }
                         }
                         return Expression(true);
                     }};

    envmap["or"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                    {
                        for (const auto &arg : args)
                        {
                            if (arg.head.type != BooleanType)
                            {
                                throw InterpreterSemanticError("Error: 'or' requires boolean arguments");
                            }
                            if (arg.head.value.bool_value)
                            {
                                return Expression(true);
                            }
                        }
                        return Expression(false);
                    }};
}
/*
 * AI assistance and AI-generated code utilized for Environment::defineRelationalOps() and all helper functions inside
 * This function sets up all the relational operators used in slisp by calling separate helper functions
 * for each one: <, >, =, <=, and >=. Each of those helpers defines the logic and stores it in the environment map
 * so they can be used in expressions later. AI helped organize the structure so I could keep things clean and avoid
 * repeating the same validation code in every operator. It also helped break things into smaller functions
 * instead of having one long block, which makes it easier to read and debug. Overall, this made the logic
 * behind defining multiple operators simpler and more consistent.
 */

void Environment::defineRelationalOps()
{
    defineLessThanOp();
    defineGreaterThanOp();
    defineEqualOp();
    defineLessEqualOp();
    defineGreaterEqualOp();
}

void Environment::defineLessThanOp()
{
    envmap["<"] = {ProcedureType, {}, [this](const std::vector<Expression> &args)
                   {
                       if (args.size() < 2)
                       {
                           throw InterpreterSemanticError("Error: < requires at least 2 arguments");
                       }
                       checkAllNumbers(args, "<");
                       for (std::size_t i = 0; i < args.size() - 1; ++i)
                       {
                           if (!(args[i].head.value.num_value < args[i + 1].head.value.num_value))
                           {
                               return Expression(false);
                           }
                       }
                       return Expression(true);
                   }};
}

void Environment::defineGreaterThanOp()
{
    envmap[">"] = {ProcedureType, {}, [this](const std::vector<Expression> &args)
                   {
                       if (args.size() < 2)
                       {
                           throw InterpreterSemanticError("Error: > requires at least 2 arguments");
                       }
                       checkAllNumbers(args, ">");
                       for (std::size_t i = 0; i < args.size() - 1; ++i)
                       {
                           if (!(args[i].head.value.num_value > args[i + 1].head.value.num_value))
                           {
                               return Expression(false);
                           }
                       }
                       return Expression(true);
                   }};
}

void Environment::defineEqualOp()
{
    envmap["="] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                   {
                       if (args.size() <= 1)
                       {
                           return Expression(true);
                       }
                       for (const auto &arg : args)
                       {
                           if (arg.head.type != NumberType)
                           {
                               throw InterpreterSemanticError("Error: Invalid argument to =");
                           }
                       }
                       double first = args[0].head.value.num_value;
                       for (std::size_t i = 1; i < args.size(); ++i)
                       {
                           if (!almost_equal(first, args[i].head.value.num_value))
                           {
                               return Expression(false);
                           }
                       }
                       return Expression(true);
                   }};
}

void Environment::defineLessEqualOp()
{
    envmap["<="] = {ProcedureType, {}, [this](const std::vector<Expression> &args)
                    {
                        if (args.size() < 2)
                        {
                            throw InterpreterSemanticError("Error: <= requires at least 2 arguments");
                        }
                        checkAllNumbers(args, "<=");
                        for (std::size_t i = 0; i < args.size() - 1; ++i)
                        {
                            if (!(args[i].head.value.num_value <= args[i + 1].head.value.num_value))
                            {
                                return Expression(false);
                            }
                        }
                        return Expression(true);
                    }};
}

void Environment::defineGreaterEqualOp()
{
    envmap[">="] = {ProcedureType, {}, [this](const std::vector<Expression> &args)
                    {
                        if (args.size() < 2)
                        {
                            throw InterpreterSemanticError("Error: >= requires at least 2 arguments");
                        }
                        checkAllNumbers(args, ">=");
                        for (std::size_t i = 0; i < args.size() - 1; ++i)
                        {
                            if (!(args[i].head.value.num_value >= args[i + 1].head.value.num_value))
                            {
                                return Expression(false);
                            }
                        }
                        return Expression(true);
                    }};
}

void Environment::checkAllNumbers(const std::vector<Expression> &args, const std::string &op)
{
    for (const auto &arg : args)
    {
        if (arg.head.type != NumberType)
        {
            throw InterpreterSemanticError("Error: Invalid argument to " + op);
        }
    }
}

void Environment::addSpecialForms()
{
    // 'if'
    defineProcedure("if", [](const std::vector<Expression> &args) -> Expression
                    {
        if (args.size() != 3) {
            throw InterpreterSemanticError("Error: 'if' requires exactly 3 arguments (condition, then, else)");
        }
        throw InterpreterSemanticError("Error: Special form 'if' must be handled by the interpreter, not called as a procedure"); });

    // 'begin'
    defineProcedure("begin", [](const std::vector<Expression> &args) -> Expression
                    {
        if (args.empty()) {
            throw InterpreterSemanticError("Error: 'begin' requires at least one sub‑expression");
        }
        throw InterpreterSemanticError("Error: Special form 'begin' must be handled by the interpreter, not called as a procedure"); });

    // 'define'
    defineProcedure("define", [](const std::vector<Expression> &args) -> Expression
                    {
        if (args.size() != 2) {
            throw InterpreterSemanticError("Error: 'define' requires exactly 2 arguments (name, value/expression)");
        }
        throw InterpreterSemanticError("Error: Special form 'define' must be handled by the interpreter, not called as a procedure"); });
}

void Environment::addMathProcedures()
{
    envmap["log10"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                       {
                           if (args.size() != 1 || args[0].head.type != NumberType)
                           {
                               throw InterpreterSemanticError("Error: log10 requires 1 numeric argument");
                           }
                           return Expression(std::log10(args[0].head.value.num_value));
                       }};

    envmap["pow"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                     {
                         if (args.size() != 2 || args[0].head.type != NumberType || args[1].head.type != NumberType)
                         {
                             throw InterpreterSemanticError("Error: pow requires 2 numeric arguments");
                         }
                         return Expression(std::pow(args[0].head.value.num_value, args[1].head.value.num_value));
                     }};

    envmap["sin"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                     {
                         if (args.size() != 1 || args[0].head.type != NumberType)
                         {
                             throw InterpreterSemanticError("Error: sin requires 1 numeric argument");
                         }
                         return Expression(std::sin(args[0].head.value.num_value));
                     }};

    envmap["cos"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                     {
                         if (args.size() != 1 || args[0].head.type != NumberType)
                         {
                             throw InterpreterSemanticError("Error: cos requires 1 numeric argument");
                         }
                         return Expression(std::cos(args[0].head.value.num_value));
                     }};

    envmap["arctan"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                        {
                            if (args.size() != 2 || args[0].head.type != NumberType || args[1].head.type != NumberType)
                            {
                                throw InterpreterSemanticError("Error: arctan requires 2 numeric arguments (y, x)");
                            }
                            return Expression(std::atan2(args[0].head.value.num_value, args[1].head.value.num_value));
                        }};
}

void Environment::definePointProcedure()
{
    envmap["point"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                       {
                           if (args.size() != 2 || args[0].head.type != NumberType || args[1].head.type != NumberType)
                           {
                               throw InterpreterSemanticError("Error: point requires 2 numeric arguments");
                           }
                           return Expression(std::make_tuple(args[0].head.value.num_value, args[1].head.value.num_value));
                       }};
}

void Environment::defineLineProcedure()
{
    envmap["line"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                      {
                          if (args.size() != 2 || args[0].head.type != PointType || args[1].head.type != PointType)
                          {
                              throw InterpreterSemanticError("Error: line expects 2 points");
                          }
                          return Expression(
                              std::make_tuple(args[0].head.value.point_value.x, args[0].head.value.point_value.y),
                              std::make_tuple(args[1].head.value.point_value.x, args[1].head.value.point_value.y));
                      }};
}

void Environment::defineArcProcedure()
{
    envmap["arc"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                     {
                         if (args.size() != 3 || args[0].head.type != PointType || args[1].head.type != PointType || args[2].head.type != NumberType)
                         {
                             throw InterpreterSemanticError("Error: arc expects (point, point, number)");
                         }
                         return Expression(
                             std::make_tuple(args[0].head.value.point_value.x, args[0].head.value.point_value.y),
                             std::make_tuple(args[1].head.value.point_value.x, args[1].head.value.point_value.y),
                             args[2].head.value.num_value);
                     }};
}

void Environment::defineRectProcedure()
{
    envmap["rect"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                      {
                          if (args.size() != 4)
                          {
                              throw InterpreterSemanticError("Error: rect requires 4 numeric arguments");
                          }
                          for (const auto &a : args)
                          {
                              if (a.head.type != NumberType)
                              {
                                  throw InterpreterSemanticError("Error: rect expects only numbers");
                              }
                          }
                          return Expression(args[0].head.value.num_value, args[1].head.value.num_value,
                                            args[2].head.value.num_value, args[3].head.value.num_value);
                      }};
}

void Environment::defineFillRectProcedure()
{
    envmap["fill_rect"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                           {
                               if (args.size() != 4 || args[0].head.type != RectType)
                               {
                                   throw InterpreterSemanticError("Error: fill_rect expects rect and 3 color values");
                               }
                               for (size_t i = 1; i <= 3; ++i)
                               {
                                   if (args[i].head.type != NumberType)
                                   {
                                       throw InterpreterSemanticError("Error: fill_rect r,g,b must be numbers");
                                   }
                                   double val = args[i].head.value.num_value;
                                   if (val < 0 || val > COLOR_CHANNEL_MAX)
                                   {
                                       throw InterpreterSemanticError("Error: color out of range 0..255");
                                   }
                               }
                               auto r = args[0].head.value.rect_value;
                               return Expression(std::make_tuple(r.x1, r.y1, r.x2, r.y2),
                                                 args[1].head.value.num_value,
                                                 args[2].head.value.num_value,
                                                 args[3].head.value.num_value);
                           }};
}

void Environment::defineEllipseProcedure()
{
    envmap["ellipse"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                         {
                             if (args.size() != 1 || args[0].head.type != RectType)
                             {
                                 throw InterpreterSemanticError("Error: ellipse expects one Rect");
                             }
                             auto r = args[0].head.value.rect_value;
                             return Expression(std::make_tuple(r.x1, r.y1, r.x2, r.y2));
                         }};
}

void Environment::defineDrawProcedure()
{
    envmap["draw"] = {ProcedureType, {}, [](const std::vector<Expression> &args)
                      {
                          for (const auto &arg : args)
                          {
                              if (arg.head.type != PointType && arg.head.type != LineType &&
                                  arg.head.type != ArcType && arg.head.type != RectType &&
                                  arg.head.type != FillRectType && arg.head.type != EllipseType)
                              {
                                  throw InterpreterSemanticError("Error: draw only accepts graphical types");
                              }
                          }
                          return Expression(); // NoneType
                      }};
}

/*
 * AI assistance and AI-generated code utilized for Environment::Environment() (including all helper functions)
 * The Environment constructor sets up the entire core functionality for the slisp interpreter,
 * including defining constants, arithmetic procedures, logical and relational operators, and special forms like define and if.
 * AI helped break each category into separate helper functions (like defineArithmeticOps, defineRelationalOps, and addSpecialForms),
 * making the code cleaner and easier to manage without cluttering the constructor itself.
 * AI also helped define all the internal logic inside those helpers, such as how to validate argument types and structure lambdas for procedures.
 * This structure made it easier to expand and test the environment while following spec requirements.
 */

/*
 * AI assistance and AI-generated code utilized for supporting Project 3 Extended Slisp (including all helper functions)
 * For Project 3, this part of the environment adds new features like graphical procedures (point, line, arc, rect, fill_rect, ellipse)
 * and extra math functions (sin, cos, pow, log10, arctan) needed to support drawing in the GUI.
 * AI helped define all of these in their own helper functions to avoid cluttering the environment constructor
 * and keep logic for each feature separate and organized.
 * It also guided the structure of each procedure using lambda expressions, type-checking, and error messages that align with spec behavior.
 * For example, arc checks for correct point types and a numeric span, while fill_rect checks color bounds and shape types.
 * AI’s influence helped keep things consistent across all graphics functions while making sure everything integrated cleanly with the rest of the interpreter.
 */

Environment::Environment()
{
    defineConstants();
    defineArithmeticOps();
    defineRelationalOps();
    defineLogicalOps();
    addMathProcedures();
    definePointProcedure();
    defineLineProcedure();
    defineArcProcedure();
    defineRectProcedure();
    defineFillRectProcedure();
    defineEllipseProcedure();
    defineDrawProcedure();
    addSpecialForms();
}
/*
 * AI assistance and AI-generated code utilized for Environment::isDefined()
 * This function checks whether a given symbol has been defined in the current environment.
 * It returns true if the symbol exists in the envmap, and false otherwise.
 * AI helped simplify the implementation by using a one-line return with map lookup logic,
 * instead of a more verbose if-statement structure.
 * The function is useful during parsing and evaluation to confirm whether a variable or procedure can be used.
 */

bool Environment::isDefined(const Symbol &symbol) const
{
    return envmap.find(symbol) != envmap.end();
}

Expression Environment::getExpression(const Symbol &symbol) const
{
    if (!isDefined(symbol))
    {
        throw InterpreterSemanticError("Error: Undefined symbol '" + symbol + "'");
    }
    return envmap.at(symbol).exp;
}

void Environment::setExpression(const Symbol &symbol, const Expression &expr)
{
    envmap[symbol] = {ExpressionType, expr, nullptr};
}

Expression Environment::applyProcedure(const std::string &func, const std::vector<Expression> &args)
{
    auto it = envmap.find(func);
    if (it == envmap.end())
    {
        throw InterpreterSemanticError("Error: Undefined function '" + func + "'");
    }
    return it->second.proc(args);
}

/*
 * AI assistance and AI-generated code utilized for Environment::isProcedure()
 * This function checks whether a given symbol in the environment is a valid procedure.
 * It looks up the symbol in the envmap and returns true only if the type is ProcedureType.
 * AI helped simplify the logic by using a single return condition instead of writing out an if-statement.
 * It also made the check more readable by suggesting use of the map iterator directly in the return expression.
 */

bool Environment::isProcedure(const Symbol &symbol) const
{
    auto it = envmap.find(symbol);
    return it != envmap.end() && it->second.type == ProcedureType;
}
/*
 * AI assistance and AI-generated code utilized for Environment::getAllSymbols()
 * This function gathers all the keys (symbol names) stored in the environment and returns them in a vector.
 * AI helped design the loop to iterate over the environment map and extract just the keys using a clean range-based loop.
 * It also suggested reserving space in the vector ahead of time for performance, which avoids extra memory reallocations.
 * This method is useful for debugging or listing all available procedures and constants in the interpreter.
 */
std::vector<std::string> Environment::getAllSymbols() const
{
    std::vector<std::string> keys;
    keys.reserve(envmap.size());
    for (const auto &p : envmap)
    {
        keys.push_back(p.first);
    }
    return keys;
}
/*
 * AI assistance and AI-generated code utilized for Environment::defineProcedure()
 * This function inserts a new procedure into the environment by assigning a ProcedureType along with the actual lambda logic.
 * AI helped match the structure used throughout the environment—wrapping the lambda in an Expression with empty value and setting the type.
 * It also helped make the function reusable by taking both the symbol name and the function itself as parameters.
 * This keeps the code for adding special forms or math functions more modular and easy to manage.
 */
void Environment::defineProcedure(
    const std::string &name,
    const std::function<Expression(const std::vector<Expression> &)> &proc)
{

    envmap[name] = {ProcedureType, Expression(), proc};
}
/*
 * AI assistance and AI-generated code utilized for Environment::snapshot()
 * This function takes a full snapshot of the current environment by returning a copy of the envmap.
 * AI suggested this approach to allow backing up the current state before evaluating expressions that could modify it.
 * The logic is simple and direct since copying the map creates a full copy of all defined symbols and their bindings.
 * It’s helpful for implementing undo functionality or safe error recovery during evaluation.
 */
Environment::Snapshot Environment::snapshot() const
{
    // Copy the entire map
    return envmap;
}
/*
 * AI assistance and AI-generated code utilized for Environment::restore()
 * This function restores the environment to a previously saved state by overwriting the envmap with a backup.
 * AI helped keep the logic minimal by directly assigning the snapshot instead of using loops or merge operations.
 * This function works together with snapshot() to allow temporary evaluation without permanently changing the environment.
 * It's useful when implementing interpreter features that require rollback on error or isolation of scope.
 */

void Environment::restore(const Snapshot &backup)
{
    // Overwrite with the saved state
    envmap = backup;
}