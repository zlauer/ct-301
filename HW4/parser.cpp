#include <iostream>
#include <stack>
#include <vector>
#include <stdexcept>

#include "element.h"
#include "operation.h"
#include "parser.h"

using namespace std;

std::vector<std::string> Parser::ToToken(const std::string& expression){
    std::vector<std::string> tokens;
    std::string fullToken;

    for (std::size_t i = 0; i < expression.length(); i++)
    {
        char current = expression[i];
        if (current == ' ')
        {
            if (!fullToken.empty())
            {
                tokens.push_back(fullToken);
                fullToken.clear();
            }
        }
        else if (current == '+' ||
            current == '-' ||
            current == '*' ||
            current == '/' ||
            current == '%'){
                if(!fullToken.empty()){
                    tokens.push_back(fullToken);
                    fullToken.clear();
                }
                tokens.push_back(std::string(1, current));
            }
        else
        {
            fullToken.push_back(current);
        }
    }

    if (!fullToken.empty())
    {
        tokens.push_back(fullToken);
    }

    return tokens;
}

int Parser::Precedence(const std::string& op){
    if(op == "+" || op == "-"){
        return 1;
    } else if (op == "*" || op == "/" || op == "%"){
        return 2;
    }

    return -1;
}

/*double Parser::ApplyOperation(double lhs, double rhs, const std::string& op){
     throw std::logic_error("not implemented");
}*/

double Parser::Evaluate(const std::string& expression){
    this->testStr = expression;

    return 0.0;
}

Element* Parser::Parse(const string& equationStr){
    this->fullStr = equationStr;
    ToToken(fullStr);

    return nullptr;
}

