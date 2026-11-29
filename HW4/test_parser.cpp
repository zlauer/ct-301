
#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>

#include "parser.h"
#include "element.h"


// --------------------------------------------------
// Test 1: Tokenization
// --------------------------------------------------

void TestToToken() {

    Parser parser;

    std::cout << "\n--- ToToken Tests ---\n";

    std::vector<std::string> expected = {
        "12", "+", "5", "*", "3"
    };

    std::vector<std::string> actual =
        parser.ToToken("12 + 5 * 3");

    assert(actual == expected);

    expected = {
        "(", "(", "12", "+", "5", ")", "*", "3", ")"
    };

    actual = parser.ToToken("((12+5)*3)");

    assert(actual == expected);

    std::cout << "ToToken tests passed!\n";
}


// --------------------------------------------------
// Test 2: Operator Precedence
// --------------------------------------------------

void TestPrecedence() {

    Parser parser;

    std::cout << "\n--- Precedence Tests ---\n";

    assert(parser.Precedence("~") == 3);

    assert(parser.Precedence("+") == 1);
    assert(parser.Precedence("-") == 1);

    assert(parser.Precedence("*") == 2);
    assert(parser.Precedence("/") == 2);
    assert(parser.Precedence("%") == 2);

    assert(parser.Precedence("(") == -1);
    assert(parser.Precedence(")") == -1);
    assert(parser.Precedence("abc") == -1);

    std::cout << "Precedence tests passed!\n";
}


// --------------------------------------------------
// Test 3: ApplyOperation
// --------------------------------------------------

void TestApplyOperation() {

    Parser parser;

    std::cout << "\n--- ApplyOperation Tests ---\n";

    // Integer arithmetic
    Element intResult = parser.ApplyOperation(
        Element(10), Element(5), '+'
    );

    assert(intResult.Value() == 15);

    intResult = parser.ApplyOperation(
        Element(10), Element(5), '-'
    );

    assert(intResult.Value() == 5);

    intResult = parser.ApplyOperation(
        Element(10), Element(5), '*'
    );

    assert(intResult.Value() == 50);

    intResult = parser.ApplyOperation(
        Element(10), Element(5), '/'
    );

    assert(intResult.Value() == 2);


    // Floating-point arithmetic
    Element doubleResult = parser.ApplyOperation(
        Element(5.5), Element(2.0), '+'
    );

    assert(std::fabs(doubleResult.Value() - 7.5) < 0.000001);

    doubleResult = parser.ApplyOperation(
        Element(5.5), Element(2.0), '*'
    );

    assert(std::fabs(doubleResult.Value() - 11.0) < 0.000001);

    std::cout << "ApplyOperation tests passed!\n";
}


// --------------------------------------------------
// Test 4: Basic Expression Evaluation
// --------------------------------------------------

void TestEvaluate() {

    Parser parser;

    std::cout << "\n--- Evaluate Tests ---\n";

    assert(parser.Evaluate("5 + 3") == 8);
    assert(parser.Evaluate("10 - 4") == 6);
    assert(parser.Evaluate("5 * 3") == 15);
    assert(parser.Evaluate("20 / 4") == 5);

    // Operator precedence
    assert(parser.Evaluate("5 + 3 * 2") == 11);
    assert(parser.Evaluate("10 - 2 * 3") == 4);
    assert(parser.Evaluate("20 / 5 + 2") == 6);

    // Floating-point expressions
    assert(std::fabs(parser.Evaluate("5.5 + 2.5") - 8.0) < 0.000001);
    assert(std::fabs(parser.Evaluate("5.5 * 2") - 11.0) < 0.000001);

    std::cout << "Evaluate tests passed!\n";
}


// --------------------------------------------------
// Test 5: Parentheses
// --------------------------------------------------

void TestParentheses() {

    Parser parser;

    std::cout << "\n--- Parentheses Tests ---\n";

    assert(parser.Evaluate("(5 + 3)") == 8);

    assert(parser.Evaluate("(5 + 3) * 2") == 16);

    assert(parser.Evaluate("5 * (3 + 2)") == 25);

    assert(parser.Evaluate("((5 + 3) * 2)") == 16);

    assert(parser.Evaluate("(2 + 3) * (4 + 1)") == 25);

    assert(parser.Evaluate("5 + (3 * (2 + 1))") == 14);

    std::cout << "Parentheses tests passed!\n";
}


// --------------------------------------------------
// Test 6: Invalid Expressions
// --------------------------------------------------

void TestInvalidExpressions() {

    Parser parser;

    std::cout << "\n--- Invalid Expression Tests ---\n";

    const std::vector<std::string> invalidExpressions = {
        "5 +",
        "",
        "5 3",
        "()",
        "(5+)",
        "5+3)",
        "(5+3",
        "5(3)",
        "(5)(3)"
    };

    for (const std::string& expression : invalidExpressions) {

        bool exceptionCaught = false;

        try {
            parser.Evaluate(expression);
        }
        catch (const std::exception& e) {
            exceptionCaught = true;
        }

        assert(exceptionCaught);
    }

    std::cout << "Invalid expression tests passed!\n";
}


// --------------------------------------------------
// Test 7: Invalid Operands
// --------------------------------------------------

void TestInvalidOperands() {

    Parser parser;

    std::cout << "\n--- Invalid Operand Tests ---\n";

    const std::vector<std::string> invalidExpressions = {
        "5 + abc",
        "5 + 3.2.1",
        "hello",
        "5.5.5 + 2",
        "12abc + 3"
    };

    for (const std::string& expression : invalidExpressions) {

        bool exceptionCaught = false;

        try {
            parser.Evaluate(expression);
        }
        catch (const std::exception& e) {
            exceptionCaught = true;
        }

        assert(exceptionCaught);
    }

    std::cout << "Invalid operand tests passed!\n";
}


// --------------------------------------------------
// Test 8: Unary Operators
// --------------------------------------------------

void TestUnaryOperators() {

    Parser parser;

    std::cout << "\n--- Unary Operator Tests ---\n";

    // Basic unary minus
    assert(parser.Evaluate("-5") == -5);
    assert(parser.Evaluate("-10") == -10);

    // Basic unary plus
    assert(parser.Evaluate("+5") == 5);
    assert(parser.Evaluate("+10") == 10);

    // Unary operators following binary operators
    assert(parser.Evaluate("5 * -3") == -15);
    assert(parser.Evaluate("5 + -3") == 2);
    assert(parser.Evaluate("5 - -3") == 8);
    assert(parser.Evaluate("5 / -5") == -1);

    // Consecutive unary operators
    assert(parser.Evaluate("--5") == 5);
    assert(parser.Evaluate("---5") == -5);
    assert(parser.Evaluate("+-5") == -5);
    assert(parser.Evaluate("-+5") == -5);
    assert(parser.Evaluate("++5") == 5);

    // Unary operators combined with precedence
    assert(parser.Evaluate("-5 * 2") == -10);
    assert(parser.Evaluate("5 + -3 * 2") == -1);
    assert(parser.Evaluate("10 / -2 + 3") == -2);

    // Unary operators inside parentheses
    assert(parser.Evaluate("(-5)") == -5);
    assert(parser.Evaluate("(5 + -3)") == 2);

    assert(parser.Evaluate("-(5 + 3)") == -8);
assert(parser.Evaluate("5 * -(3 + 2)") == -25);
assert(parser.Evaluate("-((2 + 3) * 4)") == -20);
assert(parser.Evaluate("5 - -(2 + 3)") == 10);
assert(parser.Evaluate("--(5 + 3)") == 8);

    std::cout << "Unary operator tests passed!\n";
}


// --------------------------------------------------
// Test 9: Invalid Unary Operators
// --------------------------------------------------

void TestInvalidUnaryOperators() {

    Parser parser;

    std::cout << "\n--- Invalid Unary Operator Tests ---\n";

    const std::vector<std::string> invalidExpressions = {
        "-",
        "+",
        "5 + -",
        "5 * +",
        "--",
        "5 + --",
        "5 + +-",
        "5 + - * 3"
    };

    for (const std::string& expression : invalidExpressions) {

        bool exceptionCaught = false;

        try {
            parser.Evaluate(expression);
        }
        catch (const std::exception& e) {
            exceptionCaught = true;
        }

        assert(exceptionCaught);
    }

    std::cout << "Invalid unary operator tests passed!\n";
}


// --------------------------------------------------
// Main
// --------------------------------------------------

int main() {

    TestToToken();

    TestPrecedence();

    TestApplyOperation();

    TestEvaluate();

    TestParentheses();

    TestInvalidExpressions();

    TestInvalidOperands();

    TestUnaryOperators();

    TestInvalidUnaryOperators();

    std::cout << "\nAll tests completed successfully!\n";

    return 0;
}
