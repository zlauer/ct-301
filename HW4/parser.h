#ifndef PARSER_H_INCLUDED
#define PARSER_H_INCLUDED

#include <iostream>
#include <stack>
#include <vector>

#include "element.h"

class Parser{

     private:
        std::stack <Element> operands;
        std::stack <char> operators;
        std::string fullStr;
        std::string testStr;

        

    public:
        Parser() = default;
        Element* Parse(const std::string& equationStr);

        std::vector<std::string> ToToken(const std::string& expression);
        int Precedence(const std::string& op);
        //double ApplyOperation(double lhs, double rhs, const std::string& op);
        double Evaluate(const std::string& expression);
};
#endif