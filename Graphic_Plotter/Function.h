#pragma once
#include <string>
#include "Parser.h"

class Function {
public:
    Function(const std::string& expr);

    // delete copy
    Function(const Function&) = delete;
    Function& operator=(const Function&) = delete;

    // allow move
    Function(Function&&) = default;
    Function& operator=(Function&&) = default;

    double evaluate(double x);

private:
    Parser parser;
    double var_x;
};
