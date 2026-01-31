#pragma once
#include <string>
#include "exprtk.hpp"

class Parser {
public:
    void bindVar(const std::string& name, double& ref) {
        symbol_table.add_variable(name, ref);
        expression.register_symbol_table(symbol_table);
    }

    bool compile(const std::string& expr) {
        return parser.compile(expr, expression);
    }

    double evaluate() const {
        return expression.value();
    }

private:
    exprtk::symbol_table<double> symbol_table;
    exprtk::expression<double> expression;
    exprtk::parser<double> parser;
};
