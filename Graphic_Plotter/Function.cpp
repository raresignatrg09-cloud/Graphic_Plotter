#include "Function.h"

Function::Function(const std::string& expr)
    : var_x(0.0)
{
    parser.bindVar("x", var_x);
    parser.compile(expr);
}

double Function::evaluate(double x) {
    var_x = x;
    return parser.evaluate();
}
