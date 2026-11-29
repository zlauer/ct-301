#include <iostream>
#include <string>
#include <vector>

#include "parser.h"

int main()
{
    // Create an instance of our Parser
    Parser parser;

    // Expressions to test
    std::vector<std::string> testExpressions =
    {
        "125+25",
        "12 * 5",
        "100/5",
        "50%3",
        "12+5*3",
        "42 - 8"
    };

    // Iterate through each expression
    for (const std::string& expression : testExpressions)
    {
        // Pass expression into our tokenizer
        std::vector<std::string> tokens = parser.ToToken(expression);

        // Display original expression
        std::cout << "Expression: " << expression << std::endl;

        // Display resulting tokens
        std::cout << "Tokens: ";

        for (const std::string& token : tokens)
        {
            std::cout << "[" << token << "] ";
        }

        std::cout << "\n";
        std::cout << "--------------------------\n";
    }

    std::vector<std::string> operators = {
    "+", "-", "*", "/", "%", "invalid"
};

for (const std::string& op : operators)
{
    std::cout << "Operator: " << op
              << " | Precedence: "
              << parser.Precedence(op) << '\n';
}

    return 0;
}
