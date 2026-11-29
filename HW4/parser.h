#ifndef PARSER_H_INCLUDED
#define PARSER_H_INCLUDED

#include <iostream>
#include <stack>

#include "element.h"

class Parser{
    public:
    std::stack <Element> operands;
    std::stack <char> operators;

    Parser() = default;
    Element* Parse(const std::string& equationStr);
};
#endif