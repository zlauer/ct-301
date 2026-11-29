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
            current == '%' ||
            current == '(' ||
            current == ')'){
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
    if (op == "~") {
        return 3;
    }
    if(op == "+" || op == "-"){
        return 1;
    }
    if (op == "*" || op == "/" || op == "%"){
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




Element Parser::EvaluateElement(const std::string& expression) {

    bool expectOperand = true;

    std::vector<std::string> tokens = ToToken(expression);

    // Clear stacks before beginning a new evaluation.
    while (!operands.empty()) operands.pop();
    while (!operators.empty()) operators.pop();


    // --------------------------------------------------
    // Helper: Reduce the operator at the top of the stack.
    // --------------------------------------------------

    auto reduceTopOperator = [&]() {

        if (operators.empty()) {
            throw std::runtime_error("No operator to reduce.");
        }

        char op = operators.top();
        operators.pop();

        // Unary negation requires only one operand.
        if (op == '~') {

            if (operands.empty()) {
                throw std::runtime_error("Insufficient operands");
            }

            Element operand(operands.top());
            operands.pop();

            Element result = ApplyOperation(
                Element(0), operand, '-'
            );

            operands.push(result);
        }

        // Binary operators require two operands.
        else {

            if (operands.size() < 2) {
                throw std::runtime_error("Insufficient operands");
            }

            Element rhs(operands.top());
            operands.pop();

            Element lhs(operands.top());
            operands.pop();

            Element result = ApplyOperation(lhs, rhs, op);

            operands.push(result);
        }
    };


    // --------------------------------------------------
    // Main token-processing loop.
    // --------------------------------------------------

    for (const std::string& token : tokens) {

        // 1. Opening parenthesis
        if (token == "(") {

            if (!expectOperand) {
                throw std::runtime_error("Expected an operator.");
            }

            operators.push('(');
            expectOperand = true;
        }

        // 2. Closing parenthesis
        else if (token == ")") {

            if (expectOperand) {
                throw std::runtime_error("Expected a number.");
            }

            while (!operators.empty() && operators.top() != '(') {
                reduceTopOperator();
            }

            if (operators.empty()) {
                throw std::runtime_error("Unmatched closing parenthesis");
            }

            operators.pop();
            expectOperand = false;
        }

        // 3. Arithmetic operators
        else if (Precedence(token) != -1) {

            // Unary operators
            if (expectOperand) {

                if (token == "-") {
                    operators.push('~');
                    continue;
                }

                if (token == "+") {
                    continue;
                }

                throw std::runtime_error("Expected a number.");
            }

            // Binary operators
            while (!operators.empty() &&
                   operators.top() != '(') {

                int topPrecedence =
                    operators.top() == '~'
                    ? 3
                    : Precedence(std::string(1, operators.top()));

                if (topPrecedence < Precedence(token)) {
                    break;
                }

                reduceTopOperator();
            }

            operators.push(token.at(0));
            expectOperand = true;
        }

        // 4. Operands
        else {

            if (!expectOperand) {
                throw std::runtime_error("Expected an operator.");
            }

            Element operand(token);
            operands.push(operand);

            expectOperand = false;
        }
    }


    // --------------------------------------------------
    // Final validation.
    // --------------------------------------------------

    if (expectOperand) {
        throw std::runtime_error("Expression ended abruptly");
    }


    // --------------------------------------------------
    // Reduce remaining operators.
    // --------------------------------------------------

    while (!operators.empty()) {

        if (operators.top() == '(') {
            throw std::runtime_error("Unmatched opening parenthesis");
        }

        reduceTopOperator();
    }


    // --------------------------------------------------
    // Return final result.
    // --------------------------------------------------

    if (operands.size() != 1) {
        throw std::runtime_error("Invalid expression");
    }

    return operands.top();
}

double Parser::Evaluate(const std::string& expression) {
    return EvaluateElement(expression).Value();
}



Element* Parser::Parse(const string& equationStr) {
    Element result = EvaluateElement(equationStr);

    return new Element(result);
}

