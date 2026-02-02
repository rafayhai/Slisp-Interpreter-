#include "interpreter.hpp"
#include <stack>
#include <stdexcept>
#include <iostream>
#include <deque>
#include <unordered_set>
#include "tokenize.hpp"
#include "expression.hpp"
#include "environment.hpp"
#include "interpreter_semantic_error.hpp"
#include <cctype>
#include <algorithm>

Interpreter::Interpreter()
{
    // Capture the initial keys in the environment.
    // uses envmap via helper function from environment
    protectedSymbols = env.getAllSymbols();
}

/*
 * AI assistance and AI-generated code utilized for bool Interpreter::parse();
 * This function takes an input stream containing a slisp expression and tries to parse it into an AST.
 * It starts by calling tokenize() to break the input into individual tokens and uses try-catch blocks to handle any errors during tokenization.
 * The function then ensures the token sequence is not empty and checks that it starts with an opening parenthesis, confirming it's a valid slisp expression.
 * The tokens are then placed in a deque for sequential processing, and buildAST() is used to construct the actual AST.
 * If any leftover tokens remain after parsing, the function considers it a failure to prevent malformed expressions from being processed.
 * AI helped structure this function by ensuring strict error handling and validation while keeping it clean and efficient.
 * AI also influenced the decision to use std::deque for token handling, making it easier to process tokens sequentially while maintaining flexibility.
 * Additionally, AI suggested incorporating multiple catch blocks to handle different types of errors, improving robustness and preventing crashes.
 * The function was written this way by AI to make sure expressions are parsed correctly and that the interpreter doesn't proceed with invalid input.
 */
bool Interpreter::parse(std::istream &expression) noexcept
{
    TokenSequenceType tokens;
    try
    {
        tokens = tokenize(expression);
    }
    catch (const InterpreterSemanticError &)
    {
        // Tokenization error
        return false;
    }

    if (tokens.empty())
    {
        return false;
    }
    if (tokens.front() != "(")
    {
        return false;
    }

    std::deque<std::string> tokenQueue(tokens.begin(), tokens.end());

    try
    {
        ast = buildAST(tokenQueue);
        if (!tokenQueue.empty())
        {
            // extra junk after a valid expression => parse fails
            return false;
        }
    }
    catch (const InterpreterSemanticError &)
    {
        ast = Expression();
        return false;
    }

    return !(ast.head.type == NoneType);
}

/*
 * This function builds an AST recursively from a deque of token strings, ensuring that the slisp expression is well-formed.
 * the buldAST function starts by checking for an opening parenthesis and then processes the tokens by distinguishing between sub-expressions and literal tokens, converting them into "atoms".
 * The function handles error-checking such as mismatched parentheses, unexpected tokens, and invalid symbols, throwing exceptions when applicable.
 * AI guided the design of this recursive parser by highlighting error handling and efficient token validation strategies.
 * AI development of this function also guided a proper set-up to building the AST by ensuring it is capable of handling all types of possible test cases.
 * Overall, the function guarantees that only syntactically correct expressions result in a complete AST, while malformed input triggers clear, actionable error messages.
 */
Expression Interpreter::buildAST(std::deque<std::string> &tokens)
{
    std::string token = tokens.front();
    tokens.pop_front();

    if (token == "(")
    {
        if (tokens.empty())
        {
            throw InterpreterSemanticError("Error: Mismatched parentheses.");
        }

        Expression expr;
        expr.head = parseHead(tokens);
        expr.tail = parseTail(tokens);

        if (tokens.empty())
        {
            throw InterpreterSemanticError("Error: Mismatched parentheses.");
        }

        tokens.pop_front(); // Remove ')'
        validateDefine(expr);
        return expr;
    }

    // Only valid path is with '('
    return Expression();
}

/*
 * AI assistance and AI-generated code utilized for Atom Interpreter::parseHead()
 * This function extracts and processes the head of an expression from a queue of tokens during parsing.
 * AI helped design the logic for identifying whether the head is a number, boolean, or a symbol, and introduced strict checks
 * for malformed tokens like lone parentheses or number-like strings that don’t fully parse as valid numbers.
 * The overall structure walks through error conditions in a clear order, improving parser reliability and error reporting.
 * AI also helped ensure SymbolType values are properly constructed when the token isn’t a literal, making the function more robust.
 * This function keeps the front of the token stream cleanly separated from tail parsing, improving modularity and debugging.
 */

Atom Interpreter::parseHead(std::deque<std::string> &tokens)
{
    std::string token = tokens.front();
    tokens.pop_front();

    // literal (number or boolean)
    Atom headAtom;
    if (token_to_atom(token, headAtom))
    {
        return headAtom;
    }

    // cannot be a bare parenthesis
    if (token == "(" || token == ")")
    {
        throw InterpreterSemanticError("Error: Invalid token '" + token + "'");
    }

    // if it starts like a number (digit or dot) but wasn't parsed as one above
    // it a bad number string
    char c0 = token[0];
    if ((std::isdigit(static_cast<unsigned char>(c0)) != 0) || c0 == '.')
    {
        throw InterpreterSemanticError("Error: Invalid token '" + token + "'");
    }

    // otherwise it's a symbol
    Atom sym;
    sym.type = SymbolType;
    sym.value.sym_value = token;
    return sym;
}
/*
 * AI assistance and AI-generated code utilized for std::vector<Expression> Interpreter::parseTail()
 * This function collects the "tail" of a slisp expression—everything after the head—by recursively parsing each token.
 * AI helped structure the loop to handle both nested expressions (via buildAST for open parens) and literal/symbol tokens.
 * It also contributed to managing the token stream using pop_front to ensure tokens are processed in order without extra index tracking.
 * The function builds a vector of Expression objects, distinguishing between literals and symbols using token_to_atom and fallback logic.
 * AI’s suggestions made the function readable, resilient to edge cases, and consistent with how heads are parsed in parseHead().
 */

std::vector<Expression> Interpreter::parseTail(std::deque<std::string> &tokens)
{
    std::vector<Expression> tail;

    while (!tokens.empty() && tokens.front() != ")")
    {
        if (tokens.front() == "(")
        {
            tail.push_back(buildAST(tokens));
        }
        else
        {
            std::string subToken = tokens.front();
            tokens.pop_front();

            Atom subAtom;
            if (token_to_atom(subToken, subAtom))
            {
                tail.push_back(Expression(subAtom));
            }
            else
            {
                Expression symExpr;
                symExpr.head.type = SymbolType;
                symExpr.head.value.sym_value = subToken;
                tail.push_back(symExpr);
            }
        }
    }

    return tail;
}

void Interpreter::validateDefine(const Expression &expr)
{
    if (expr.head.type == SymbolType && expr.head.value.sym_value == "define")
    {
        if (expr.tail.empty())
        {
            throw InterpreterSemanticError("Error: Invalid syntax in 'define'.");
        }
    }
}

Expression Interpreter::eval()
{
    if (ast.head.type == NoneType)
    {
        throw InterpreterSemanticError("Error: No valid expression to evaluate (parse failed).");
    }
    return evalExpression(ast);
}

/*
 * AI assistance and AI-generated code utilized for Expression Interpreter::evalExpression()
 * This function evaluates a given slisp expression based on its type and structure.
 * If the expression starts with a symbol, AI helped structure the logic to check if it's a special form like "if", "begin", or "define" and delegate accordingly.
 * AI also guided the clean use of env lookups for variables and zero-arg procedures, and provided a way to evaluate each tail sub-expression before applying a procedure.
 * Based on instructor feedback, this function was moved from Environment to Interpreter since expression evaluation is a core task of the interpreter, not the environment.
 * The final design uses helper functions to keep things organized and reduces function size, while preserving readable control flow and accurate error handling.
 */

Expression Interpreter::evalExpression(const Expression &expr)
{
    if (expr.head.type == SymbolType)
    {
        const std::string name = expr.head.value.sym_value;

        // dispatch to our three helpers
        if (name == "if")
        {
            return handleIfForm(expr.tail);
        }
        if (name == "begin")
        {
            return handleBeginForm(expr.tail);
        }
        if (name == "define")
        {
            return handleDefineForm(expr.tail);
        }

        // zero‑arg symbol lookup or call
        if (expr.tail.empty())
        {
            if (env.isDefined(name) && env.isProcedure(name))
            {
                return env.applyProcedure(name, {});
            }
            return env.getExpression(name);
        }
        // normal proc call
        std::vector<Expression> evaluated;
        evaluated.reserve(expr.tail.size());
        for (const auto &sub : expr.tail)
        {
            evaluated.push_back(evalExpression(sub));
        }
        return env.applyProcedure(name, evaluated);
    }

    // literal number or boolean
    if (expr.head.type == NumberType || expr.head.type == BooleanType)
    {
        return expr;
    }

    throw InterpreterSemanticError("Error: Invalid expression");
}

/*
 * AI assistance and AI-generated code utilized for Expression Interpreter::handleDefineForm()
 * This helper handles the define special form, allowing users to bind symbols to values or define named functions.
 * AI helped structure this by first checking if the definition is a function, and if not, validating that a symbol name is being defined.
 * It also suggested checking for redefinition of protected built-in symbols and simplifying the evaluation of the value before storing it in the environment.
 * The use of clear error messages and separation of logic for variable vs. function definition was influenced by AI suggestions for better readability and modularity.
 * By isolating this logic in a helper, it reduces complexity in the main eval function and keeps the define behavior easy to manage.
 */

Expression Interpreter::handleDefineForm(const std::vector<Expression> &args)
{
    if (args.size() != 2)
    {
        throw InterpreterSemanticError("Error: Invalid define syntax");
    }

    if (!args[0].tail.empty())
    {
        return handleFunctionDefinition(args);
    }

    if (args[0].head.type != SymbolType)
    {
        throw InterpreterSemanticError(
            "Error: define expects a symbol as the first argument");
    }

    std::string varName = args[0].head.value.sym_value;

    if (std::find(protectedSymbols.begin(),
                  protectedSymbols.end(),
                  varName) != protectedSymbols.end())
    {
        throw InterpreterSemanticError(
            "Error: Cannot redefine built-in symbol '" + varName + "'");
    }

    Expression value = evalExpression(args[1]);
    env.setExpression(varName, value);
    return value;
}
/*
 * AI assistance and AI-generated code utilized for Expression Interpreter::handleFunctionDefinition()
 * This helper defines user functions by parsing parameter names and capturing the function body as a closure.
 * AI assisted in building the lambda expression that stores the function logic, including validating the number of arguments at call time and scoping behavior.
 * It also helped suggest the use of env.snapshot() and restore() to temporarily bind variables without affecting the outer scope, which prevents side effects.
 * Each parameter is checked to ensure it's a symbol, and the closure evaluates the body using the arguments passed.
 * This keeps user-defined functions both flexible and safe to execute while maintaining clear error handling.
 */

Expression Interpreter::handleFunctionDefinition(const std::vector<Expression> &args)
{
    if (args[0].head.type != SymbolType)
    {
        throw InterpreterSemanticError("Error: Invalid function name in define");
    }
    std::string funcName = args[0].head.value.sym_value;

    if (std::find(protectedSymbols.begin(),
                  protectedSymbols.end(),
                  funcName) != protectedSymbols.end())
    {
        throw InterpreterSemanticError(
            "Error: Cannot redefine built-in symbol '" + funcName + "'");
    }

    std::vector<std::string> params;
    for (const auto &p : args[0].tail)
    {
        if (p.head.type != SymbolType)
        {
            throw InterpreterSemanticError(
                "Error: Invalid parameter in function definition");
        }
        params.push_back(p.head.value.sym_value);
    }

    Expression closureBody = args[1];
    auto closure = [this, params, closureBody](const std::vector<Expression> &callArgs) -> Expression
    {
        if (callArgs.size() != params.size())
        {
            throw InterpreterSemanticError(
                "Error: Incorrect number of arguments passed to function");
        }
        auto backup = env.snapshot();
        for (size_t i = 0; i < params.size(); ++i)
        {
            env.setExpression(params[i], callArgs[i]);
        }
        Expression result = evalExpression(closureBody);
        env.restore(backup);
        return result;
    };

    env.defineProcedure(funcName, closure);
    return Expression();
}

/*
 * AI assistance and AI-generated code utilized for Expression Interpreter::handleIfForm()
 * This function evaluates the "if" special form by checking that the condition is a boolean and only evaluating the appropriate branch.
 * AI helped design this logic to ensure the then/else branches aren’t both evaluated, and only one is chosen based on the condition.
 * It also suggested a readable structure using ternary logic and helped enforce argument count and type validation up front.
 * This structure avoids unnecessary evaluation, which is important for control flow and performance in slisp programs.
 * AI also contributed to consistent error messages when the form is misused or passed the wrong number of arguments.
 */

Expression Interpreter::handleIfForm(const std::vector<Expression> &args)
{
    if (args.size() != 3)
    {
        throw InterpreterSemanticError("Error: if requires 3 arguments");
    }
    Expression cond = evalExpression(args[0]);
    if (cond.head.type != BooleanType)
    {
        throw InterpreterSemanticError("Error: if condition must be boolean");
    }
    return evalExpression(
        cond.head.value.bool_value ? args[1] : args[2]);
}

/*
 * AI assistance and AI-generated code utilized for Expression Interpreter::handleBeginForm()
 * This function handles the "begin" special form by evaluating all sub-expressions in sequence and returning the last one.
 * AI suggested using a loop to store the result of each evaluation and return the final value, instead of building a new structure or evaluating recursively.
 * It also helped enforce that at least one argument is passed, and provided a simple and readable way to process the sequence.
 * This keeps the function compact and ensures that slisp programs using begin blocks return the correct result from the final expression.
 */

Expression Interpreter::handleBeginForm(const std::vector<Expression> &args)
{
    if (args.empty())
    {
        throw InterpreterSemanticError("Error: begin requires at least 1 argument");
    }
    Expression result;
    for (const auto &e : args)
    {
        result = evalExpression(e);
    }
    return result;
}