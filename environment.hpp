#ifndef ENVIRONMENT_HPP
#define ENVIRONMENT_HPP

#include <map>
#include <functional>
#include "expression.hpp"

class Environment
{
public:
    Environment();

    bool isDefined(const Symbol &symbol) const;
    Expression getExpression(const Symbol &symbol) const;
    void setExpression(const Symbol &symbol, const Expression &expr);
    Expression applyProcedure(const std::string &func, const std::vector<Expression> &args);
    bool isProcedure(const Symbol &symbol) const;

    enum EnvResultType
    {
        ExpressionType,
        ProcedureType
    };
    struct EnvResult
    {
        EnvResultType type;
        Expression exp;
        std::function<Expression(const std::vector<Expression> &)> proc;
    };
    using Snapshot = std::map<Symbol, EnvResult>;


    void defineConstants();
    void defineArithmeticOps();
    void defineRelationalOps();
    void defineLogicalOps();
    void addMathProcedures();
    void definePointProcedure();
    void defineLineProcedure();
    void defineArcProcedure();
    void defineRectProcedure();
    void defineFillRectProcedure();
    void defineEllipseProcedure();
    void defineDrawProcedure();
    void addSpecialForms();
    void defineDefineForm();
    void defineIfForm();
    void defineBeginForm();
    void defineLessThanOp();
    void defineGreaterThanOp();
    void defineEqualOp();
    void defineLessEqualOp();
    void defineGreaterEqualOp();
    static void checkAllNumbers(const std::vector<Expression> &args, const std::string &op);
    static std::function<Expression(const std::vector<Expression>&)> buildAddProc();
    static std::function<Expression(const std::vector<Expression>&)> buildSubtractProc();
    static std::function<Expression(const std::vector<Expression>&)> buildMultiplyProc();
    static std::function<Expression(const std::vector<Expression>&)> buildDivideProc();




    std::vector<std::string> getAllSymbols() const;

    void defineProcedure(
        const std::string &name,
        const std::function<Expression(const std::vector<Expression> &)> &proc);

    Snapshot snapshot() const;

    void restore(const Snapshot &backup);

private:
    std::map<Symbol, EnvResult> envmap;
};

#endif
