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

Element Parser::ApplyOperation(const Element& lhs, const Element& rhs, char op){
     Operation calculation(lhs, op, rhs);

    if (calculation.IsDouble())
    {
        return Element(calculation.DoubleValue());
    }

    return Element(calculation.IntValue());
}

double Parser::Evaluate(const std::string& expression){
    std::vector<string> tokens = ToToken(expression);
    while (!operands.empty()){ operands.pop(); }

    while (!operators.empty()){ operators.pop(); }

    for (const std::string& token : tokens){
        if(Precedence(token) != -1){
            while (!operators.empty() && Precedence(std::string(1, operators.top())) >= Precedence(token))
            {
                if (operands.size() < 2){ throw std::runtime_error("Insufficient operands"); }

                char op = operators.top();
                operators.pop();

                Element rhs(operands.top());
                operands.pop();

                Element lhs(operands.top());
                operands.pop();

                Element result = ApplyOperation(lhs, rhs, op);
                operands.push(result);
            }

            char operate = token.at(0);
            this->operators.push(operate);

            }else{
                Element operand(token);
                this->operands.push(operand);
            }
    }

    while (!operators.empty()){
        if (operands.size() < 2){ throw std::runtime_error("Insufficient operands"); }
        char op = operators.top();
        operators.pop();

        Element rhs(operands.top());
        operands.pop();

        Element lhs(operands.top());
        operands.pop();

        Element result = ApplyOperation(lhs, rhs, op);
        operands.push(result);
    }

    if (operands.size() != 1){
    throw std::runtime_error("Invalid expression");
    }

    return operands.top().Value();
}

Element* Parser::Parse(const string& equationStr){
    this->fullStr = equationStr;
    ToToken(fullStr);

    return nullptr;
}

