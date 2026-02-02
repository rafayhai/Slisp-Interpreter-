// TODO: ADD YOUR CATCH UNIT TESTS HERE

#define CATCH_CONFIG_MAIN
#define CATCH_CONFIG_COLOUR_NONE

#include "catch.hpp"

#include <sstream>
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <limits>

#include "interpreter.hpp"
#include "tokenize.hpp"
#include "expression.hpp"
#include "interpreter_semantic_error.hpp"
#include "test_config.hpp.in"
#include "environment.hpp"

//Named constants to replace magic numbers
static const double VAL_4        = 4.0;
static const double VAL_5        = 5.0;
static const double VAL_6        = 6.0;
static const double VAL_3        = 3.0;
static const double VAL_2        = 2.0;
static const double VAL_34       = 1.0;
static const double VAL_9        = 9.0;
static const double VAL_43       = 43.0;
static const double VAL_25       = 25.0;
static const double VAL_3_14     = 3.14;
static const double VAL_10       = 10.0;
static const double VAL_NEG5     = -5.0;
static const double VAL_42       = 42.0;
static const double VAL_999      = 999.0;
static const double VAL_1000     = 1000.0;
static const double VAL_PI       = std::atan2(0, -1);
static const int    TYPE_UNKNOWN = 999;

static const std::size_t SIZE_3 = 3;
static const std::size_t SIZE_4 = 4;

// A helper for programs that must parse & evaluate successfully.
/*
 * AI assistance and AI-generated code utilized for ut_run():
 * This helper function parses and evaluates a Slisp program string in one step. 
 * AI suggested creating a single utility function to avoid repeating parse and evaluate logic in every test. 
 * We use an istringstream to simulate input, then rely on Catch2 macros to check for errors. 
 * If parsing or evaluation fails, the test fails, ensuring clear reporting of issues. 
 * Returning the final Expression object lets each test easily verify the interpreter's output. 
 * This approach keeps our test code simpler and more readable overall.
 */
static Expression ut_run(const std::string &program) {
    std::istringstream iss(program);
    Interpreter interp;
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    Expression result;
    REQUIRE_NOTHROW(result = interp.eval());
    return result;
}



TEST_CASE("Interpreter: Basic Literals & Define", "[interpreter]") {
    REQUIRE(ut_run("(4)")    == Expression(VAL_4));
    REQUIRE(ut_run("(True)") == Expression(true));
    REQUIRE(ut_run("(False)")== Expression(false));
    REQUIRE(ut_run("(pi)")   == Expression(VAL_PI));

    // define usage
    REQUIRE(ut_run("(begin (define x 10) x)")          == Expression(VAL_10));
    REQUIRE(ut_run("(begin (define ans (+ 2 3)) ans)") == Expression(VAL_5));
}

TEST_CASE("Interpreter: Basic Arithmetic", "[interpreter]") {
    REQUIRE(ut_run("(+ 1 2)")   == Expression(VAL_3));
    REQUIRE(ut_run("(- 5)")     == Expression(VAL_NEG5));
    REQUIRE(ut_run("(- 5 2)")   == Expression(VAL_3));
    REQUIRE(ut_run("(* 2 3)")   == Expression(VAL_6));
    REQUIRE(ut_run("(/ 10 2)")  == Expression(VAL_5));
}

TEST_CASE("Interpreter: Relational & Logical", "[interpreter]") {
    REQUIRE(ut_run("(< 1 2)")   == Expression(true));
    REQUIRE(ut_run("(> 2 1)")   == Expression(true));
    REQUIRE(ut_run("(<= 1 1)")  == Expression(true));
    REQUIRE(ut_run("(>= 2 2)")  == Expression(true));
    REQUIRE(ut_run("(= 3 3)")   == Expression(true));

    REQUIRE(ut_run("(not True)")         == Expression(false));
    REQUIRE(ut_run("(and True False)")   == Expression(false));
    REQUIRE(ut_run("(or False True)")    == Expression(true));
}

TEST_CASE("Interpreter: Special Forms if, begin", "[interpreter]") {
    REQUIRE(ut_run("(if True (1) (2))") == Expression(VAL_34));
    REQUIRE(ut_run("(if False (1) (2))")== Expression(VAL_2));

    std::string prog = "(begin (define x 4) (define y 5) (+ x y))";
    REQUIRE(ut_run(prog) == Expression(VAL_9));
}

TEST_CASE("Interpreter: Nested Expression", "[interpreter]") {
    std::string prog = "(+ (+ 10 1) (+ 30 (+ 1 1)))";
    REQUIRE(ut_run(prog) == Expression(VAL_43));
}

TEST_CASE("Environment: Basic Function & (=) procedure", "[environment]") {
    REQUIRE(ut_run("(begin (define (square x) (* x x)) (square 5))") == Expression(VAL_25));
    REQUIRE(ut_run("(= 3.14 3.14)") == Expression(true));
    REQUIRE(ut_run("(= 42)")        == Expression(true));
    REQUIRE(ut_run("(=)")           == Expression(true));
}

//Tokenizer: Basic Coverage 
/*
 * AI assistance and AI-generated code utilized for tokenizer tests:
 * These test cases ensure the tokenize() function handles different input formats correctly. 
 * AI suggested verifying a variety of patterns, such as basic parentheses and symbols, numbers starting with a dot, and exponent forms. 
 * Each test checks that the resulting token list matches our expectations in size and content. 
 * By covering common edge cases like letters after an exponent and valid floating point numbers, 
 * we increase our confidence that tokenization works for typical Slisp inputs. 
 * This approach keeps our tests focused on specific scenarios while maintaining readability.
 */

TEST_CASE("Tokenizer: Basic Parentheses & Symbols", "[tokenize]") {
    std::string prog = "(foo bar)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    REQUIRE(tokens.size() == SIZE_4);
    REQUIRE(tokens[0] == "(");
    REQUIRE(tokens[1] == "foo");
    REQUIRE(tokens[2] == "bar");
    REQUIRE(tokens[3] == ")");
}

TEST_CASE("Tokenizer: Number Starting with Dot", "[tokenize]") {
    std::string prog = "(.5)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    REQUIRE(tokens.size() == SIZE_3);
    REQUIRE(tokens[1] == ".5");
}

TEST_CASE("Tokenizer: Exponent with Sign", "[tokenize]") {
    std::string prog = "(1e-3 1e+3)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    REQUIRE(tokens.size() == SIZE_4);
    REQUIRE(tokens[1] == "1e-3");
    REQUIRE(tokens[2] == "1e+3");
}

TEST_CASE("Tokenizer: Numeric with Letters After Exponent", "[tokenize]") {
    std::string prog = "(1.23e+abc)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    REQUIRE(tokens.size() == SIZE_3);
    REQUIRE(tokens[1] == "1.23e+abc");
}

//Valid floating point number
TEST_CASE("Tokenizer: Valid floating point number", "[tokenize]") {
    std::string prog = "(123.456)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    REQUIRE(tokens.size() == SIZE_3);
    REQUIRE(tokens[1] == "123.456");
}

//Expression -Basic Equality & Stream 

/*
 * AI assistance and AI-generated code utilized for Expression tests:
 * These tests check that our Expression class correctly implements equality, output formatting, and proper behavior of its constructors and helper functions.
 * We verify that default-constructed expressions (NoneType) compare equal to each other and not equal to expressions holding other values.
 * The tests also simulate an unknown type in operator== to ensure the default branch returns false.
 * Additionally, we test the direct symbol constructor to confirm it sets the type and symbol string properly.
 * Finally, the atom_to_token tests ensure that atoms of different types (symbol, boolean, number) are converted into the expected string representations.
 * This set of tests helps us ensure that the Expression class behaves as expected in common use cases.
 */

TEST_CASE("Expression: NoneType & equality", "[expression]") {
    Expression e1;
    Expression e2;
    REQUIRE(e1 == e2);

    Expression e3(true);
    REQUIRE_FALSE(e1 == e3);

    Expression e4(VAL_3_14);
    REQUIRE_FALSE(e1 == e4);

    Expression e5(std::string("sym"));
    REQUIRE_FALSE(e1 == e5);
}

TEST_CASE("Expression: Stream Output", "[expression]") {
    Expression lit(VAL_42);
    std::ostringstream oss;
    oss << lit;
    REQUIRE(oss.str().find("42") != std::string::npos);
}

//operator== default branch for unknown type in Expression
TEST_CASE("Expression: operator== default case for unknown type", "[expression]") {
    Expression e1(VAL_42);
    Expression e2(VAL_42);
    e1.head.type = static_cast<decltype(e1.head.type)>(TYPE_UNKNOWN);
    REQUIRE_FALSE(e1 == e2);
}

// direct symbol constructor coverage 
TEST_CASE("Expression: direct symbol constructor coverage", "[expression]") {
    Expression symExp(std::string("mySymbol"));
    REQUIRE(symExp.head.type == SymbolType);
    REQUIRE(symExp.head.value.sym_value == "mySymbol");
}

// Minimal Error Handling

TEST_CASE("Interpreter: parse failure", "[interpreter]") {
    {
        std::string prog = "(+ 1 2";
        std::istringstream iss(prog);
        Interpreter interp;
        bool ok = interp.parse(iss);
        REQUIRE(ok == false);
    }
    {
        std::string prog = "(+ 1 2) extra";
        std::istringstream iss(prog);
        Interpreter interp;
        bool ok = interp.parse(iss);
        REQUIRE(ok == false);
    }
}

TEST_CASE("Environment: divide by zero", "[environment]") {
    std::string prog = "(/ 4 0)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Environment: log10 requires numeric argument", "[environment]") {
    std::string prog = "(log10 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}


// Environment Exception Coverage
/*
 * AI assistance and AI-generated code utilized for Environment Exception Coverage tests:
 * These tests check that our Environment module correctly throws exceptions for various invalid operations.
 * We simulate error cases like passing non-numeric values to arithmetic operators, giving an incorrect number of arguments,
 * and invalid syntax in function definitions. AI helped us figure out which errors were important to test so that the interpreter
 * behaves as expected when facing bad input. The tests use REQUIRE_THROWS_AS to verify that the proper InterpreterSemanticError
 * is thrown in each case. This ensures our error handling in Environment.cpp is robust and that all these paths are executed.
 */

TEST_CASE("Cover: Invalid argument to +", "[environment]") {
    std::string prog = "(+ 1 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to -", "[environment]") {
    std::string prog = "(- 1 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to *", "[environment]") {
    std::string prog = "(* 2 False)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: / requires 2 arguments", "[environment]") {
    std::string prog = "(/ 10)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to /", "[environment]") {
    std::string prog = "(/ 6 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: < requires at least 2 arguments", "[environment]") {
    std::string prog = "(< 1)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to < (non-numeric)", "[environment]") {
    std::string prog = "(< 1 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: > requires at least 2 arguments", "[environment]") {
    std::string prog = "(> 2)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to > (non-numeric)", "[environment]") {
    std::string prog = "(> 2 False)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to =", "[environment]") {
    std::string prog = "(= 1 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: <= requires 2 arguments", "[environment]") {
    std::string prog = "(<= 1)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to <= (non-numeric)", "[environment]") {
    std::string prog = "(<= 1 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: >= requires 2 arguments", "[environment]") {
    std::string prog = "(>= 2)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid argument to >= (non-numeric)", "[environment]") {
    std::string prog = "(>= 2 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
} 

TEST_CASE("Cover: 'not' requires 1 boolean argument", "[environment]") {
    std::string prog = "(not 1)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: 'and' requires boolean", "[environment]") {
    std::string prog = "(and True 0)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: 'or' requires boolean", "[environment]") {
    std::string prog = "(or 1 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    REQUIRE(interp.parse(iss));
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid define syntax #1", "[environment]") {
    // Use (define x 1 2) so that parse succeeds but evaluation sees 3 arguments.
    std::string prog = "(define x 1 2)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid define syntax #2", "[environment]") {
    std::string prog = "(define x)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid function name in define", "[environment]") {
    std::string prog = "(begin (define (3 x) (4)))";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Invalid parameter in function define", "[environment]") {
    std::string prog = "(begin (define (foo x 12) (* x 12)))";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Incorrect number of args to user function", "[environment]") {
    std::string prog = R"(
      (begin
        (define (foo x) (+ x 1))
        (foo 2 3)
      )
    )";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: if requires 3 arguments", "[environment]") {
    std::string prog = "(if True (1))";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: if condition must be boolean", "[environment]") {
    std::string prog = "(if 42 (1) (2))";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: begin requires at least 1 argument", "[environment]") {
    std::string prog = "(begin)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: invalid set syntax", "[environment]") {
    std::string prog = "(set x y z)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: pow requires numeric arguments", "[environment]") {
    std::string prog = "(pow 10 True)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Cover: Undefined function error", "[environment]") {
    std::string prog = "(foo 1 2)";
    Interpreter interp;
    std::istringstream iss(prog);
    bool ok = interp.parse(iss);
    REQUIRE(ok == true);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}


/*
 * AI assistance and AI-generated code utilized for the 6 tests below
 * These tests check the special cases for our Expression and Tokenizer modules.
 * We verify that trailing ')' characters are removed properly in token_to_atom, and that operator<< prints multiple subexpressions correctly.
 * The tests also cover the direct symbol constructor and atom_to_token to ensure symbols, booleans, and numbers are handled as expected.
 * For the Tokenizer, we test that comments are skipped, that numbers with extra decimal points are processed correctly, and that trailing alphanumeric characters are tokenized.
 * AI helped us pick these edge cases to make sure all parts of the code are exercised and work as intended.
 * This approach helps catch bugs in the less common paths without affecting the core logic.
 */
// token_to_atom: Test removal of trailing ')' characters
TEST_CASE("Cover: token_to_atom trailing parentheses removal", "[expression]") {
    std::string token = "42)))";
    Atom a;
    bool success = token_to_atom(token, a);
    REQUIRE(success == true);
    REQUIRE(a.type == NumberType);
    REQUIRE(a.value.num_value == VAL_42);
}

// operator<<: Test printing with multiple tail subexpressions
TEST_CASE("Cover: operator<< multiple subexps", "[expression]") {
    Expression head(VAL_999);
    head.tail.push_back(Expression(VAL_1000));
    head.tail.push_back(Expression(std::string("SYM")));
    std::ostringstream oss;
    oss << head;
    std::string out = oss.str();
    REQUIRE(out.find("(999")   != std::string::npos);
    REQUIRE(out.find("(1000)") != std::string::npos);
}

// Test direct symbol constructor
TEST_CASE("Expression - direct symbol constructor coverage", "[expression]") {
    Expression symExp(std::string("mySymbol"));
    REQUIRE(symExp.head.type == SymbolType);
    REQUIRE(symExp.head.value.sym_value == "mySymbol");

    Expression symExp2(std::string("mySymbol"));
    Expression symExp3(std::string("other"));
    REQUIRE(symExp == symExp2);
    REQUIRE_FALSE(symExp == symExp3);
}

// --- Tokenizer: Additional Coverage ---
/*
 * AI assistance and AI-generated code utilized for these Interpreter additional coverage tests.
 * These tests cover edge cases and exception paths in the Interpreter's parsing functionality.
 * They check for behavior when encountering extremely large exponents, unexpected closing parentheses, and invalid tokens.
 * The tests also verify that the parser correctly identifies invalid top-level tokens and malformed 'define' syntax.
 * Additionally, a test simulates a stream error to ensure that the catch-all error handling in parse() is exercised.
 * This set of tests was developed with AI support to help identify and cover rare error conditions.
 * They help ensure that the interpreter handles faulty input gracefully without affecting normal operation.
 */

TEST_CASE("Cover: skip line comments in tokenize", "[tokenize]") {
    std::string prog = R"(; this is a comment
(4)
)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    REQUIRE(tokens.size() == SIZE_3);
    REQUIRE(tokens[0] == "(");
    REQUIRE(tokens[1] == "4");
    REQUIRE(tokens[2] == ")");
}

TEST_CASE("Cover: second decimal check in tokenize", "[tokenize]") {
    std::string prog = "(1.2.3)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    //Expect at least 3 tokens
    REQUIRE(tokens.size() >= SIZE_3);
    REQUIRE(tokens[0] == "(");
    REQUIRE(tokens[1].find("1.2") != std::string::npos);
    REQUIRE(tokens.back() == ")");
}

//Trailing alphanumerics after number
TEST_CASE("Cover: trailing alphanumerics after number", "[tokenize]") {
    std::string prog = "(123abc)";
    std::istringstream iss(prog);
    auto tokens = tokenize(iss);
    REQUIRE(tokens.size() == SIZE_3);
    REQUIRE(tokens[1] == "123abc");
}

TEST_CASE("Interpreter: parse big exponent => coverage for catch(...)", "[interpreter]") {
    std::string prog = R"(
       (1e9999999999999999999999999999999999999999999)
    )";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE_NOTHROW(interp.parse(iss));
    SUCCEED("No crash => coverage for catch(...) if exception is thrown");
}

TEST_CASE("Interpreter: unexpected closing paren coverage", "[interpreter]") {
    std::string prog = ")";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == false);
}

TEST_CASE("Interpreter: invalid top-level token coverage", "[interpreter]") {
    std::string prog = "hello";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == false);
}

TEST_CASE("Interpreter: invalid token inside expression coverage", "[interpreter]") {
    std::string prog = "(+ 1 *bad)";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == true);
}

TEST_CASE("Interpreter: isValidSymbol remainder coverage", "[interpreter]") {
    std::string prog = "(some$badSymbol)";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == false);
}

TEST_CASE("Interpreter: unexpected end of input", "[interpreter]") {
    std::string prog = "(";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == false);
}

TEST_CASE("Interpreter: mismatched parentheses", "[interpreter]") {
    std::string prog = "(()";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == false);
}

TEST_CASE("Interpreter: invalid syntax in 'define'", "[interpreter]") {
    std::string prog = "(define)";
    std::istringstream iss(prog);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == false);
    REQUIRE_THROWS_AS(interp.eval(), InterpreterSemanticError);
}

TEST_CASE("Interpreter: parse catch(...) block", "[interpreter]") {
    std::istringstream iss("");
    iss.setstate(std::ios::badbit);
    Interpreter interp;
    REQUIRE(interp.parse(iss) == false);
}



