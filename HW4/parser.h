#ifndef PARSER_H_INCLUDED
#define PARSER_H_INCLUDED

#include "element.h"

class Parser{
    public:
    stack <Element> operands;
    stack <char> operators;

    Parser() = default;
    Element*Parse(const string& equationStr);
}
#endif