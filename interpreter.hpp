#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

// system includes
#include <string>
#include <istream>
#include <vector>
#include <deque>


#include "expression.hpp"
#include "environment.hpp"


class Interpreter {
public:
    bool parse(std::istream &expression) noexcept;
    Interpreter();
    Expression eval();
    Expression evalExpression(const Expression &expr);
    Expression handleFunctionDefinition(const std::vector<Expression> &args);



protected:
    Environment env;
    Expression ast;
    std::vector<Atom> graphics;
    Expression buildAST(std::deque<std::string> &tokens); 
    static Atom parseHead(std::deque<std::string> &tokens);
    std::vector<Expression> parseTail(std::deque<std::string> &tokens);
    static void validateDefine(const Expression &expr);
    Expression handleDefineForm(const std::vector<Expression> &args);
    Expression handleIfForm   (const std::vector<Expression> &args);
    Expression handleBeginForm(const std::vector<Expression> &args);
    std::vector<std::string> protectedSymbols;

};


#endif
