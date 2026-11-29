
#include <iostream>
#include <cassert>
#include <stdexcept>
#include <vector>
#include <string>

#include "parser.h"
#include "element.h"
#include "operation.h"

using namespace std;


// ==================================================
// 1. ToToken Tests
// ==================================================

void TestToToken() {
    Parser parser;

    cout << "--- ToToken Tests ---" << endl;

    vector<string> tokens = parser.ToToken("5 + 3 * 2");

    assert(tokens.size() == 5);
    assert(tokens[0] == "5");
    assert(tokens[1] == "+");
    assert(tokens[2] == "3");
    assert(tokens[3] == "*");
    assert(tokens[4] == "2");

    tokens = parser.ToToken("(5 + 3) * 2");

    assert(tokens.size() == 7);
    assert(tokens[0] == "(");
    assert(tokens[1] == "5");
    assert(tokens[2] == "+");
    assert(tokens[3] == "3");
    assert(tokens[4] == ")");
    assert(tokens[5] == "*");
    assert(tokens[6] == "2");

    tokens = parser.ToToken("12.5 + 3.25");

    assert(tokens.size() == 3);
    assert(tokens[0] == "12.5");
    assert(tokens[1] == "+");
    assert(tokens[2] == "3.25");

    cout << "ToToken tests passed!" << endl;
}


// ==================================================
// 2. Precedence Tests
// ==================================================

void TestPrecedence() {
    Parser parser;

    cout << "--- Precedence Tests ---" << endl;

    assert(parser.Precedence("+") == 1);
    assert(parser.Precedence("-") == 1);

    assert(parser.Precedence("*") == 2);
    assert(parser.Precedence("/") == 2);
    assert(parser.Precedence("%") == 2);

    assert(parser.Precedence("~") == 3);

    assert(parser.Precedence("(") == -1);
    assert(parser.Precedence("invalid") == -1);

    cout << "Precedence tests passed!" << endl;
}


// ==================================================
// 3. ApplyOperation Tests
// ==================================================

void TestApplyOperation() {
    Parser parser;

    cout << "--- ApplyOperation Tests ---" << endl;

    Element lhs(10);
    Element rhs(5);

    Element result = parser.ApplyOperation(lhs, rhs, '+');
    assert(result.Value() == 15);

    result = parser.ApplyOperation(lhs, rhs, '-');
    assert(result.Value() == 5);

    result = parser.ApplyOperation(lhs, rhs, '*');
    assert(result.Value() == 50);

    result = parser.ApplyOperation(lhs, rhs, '/');
    assert(result.Value() == 2);

    Element decimal(2.5);

    result = parser.ApplyOperation(lhs, decimal, '+');
    assert(result.Value() == 12.5);
    assert(result.IsDouble());

    cout << "ApplyOperation tests passed!" << endl;
}


// ==================================================
// 4. Evaluate Tests
// ==================================================

void TestEvaluate() {
    Parser parser;

    cout << "--- Evaluate Tests ---" << endl;

    assert(parser.Evaluate("5 + 3") == 8);
    assert(parser.Evaluate("10 - 4") == 6);
    assert(parser.Evaluate("6 * 7") == 42);
    assert(parser.Evaluate("20 / 5") == 4);

    assert(parser.Evaluate("5 + 3 * 2") == 11);
    assert(parser.Evaluate("10 - 2 * 3") == 4);
    assert(parser.Evaluate("20 / 5 + 3") == 7);

    assert(parser.Evaluate("5.5 + 2.5") == 8.0);
    assert(parser.Evaluate("10 / 4.0") == 2.5);

    cout << "Evaluate tests passed!" << endl;
}


// ==================================================
// 5. Parentheses Tests
// ==================================================

void TestParentheses() {
    Parser parser;

    cout << "--- Parentheses Tests ---" << endl;

    assert(parser.Evaluate("(5 + 3)") == 8);
    assert(parser.Evaluate("(5 + 3) * 2") == 16);
    assert(parser.Evaluate("5 * (3 + 2)") == 25);

    assert(parser.Evaluate("(2 + 3) * (4 + 1)") == 25);
    assert(parser.Evaluate("((2 + 3) * 4)") == 20);

    cout << "Parentheses tests passed!" << endl;
}


// ==================================================
// 6. Unary Operator Tests
// ==================================================

void TestUnaryOperators() {
    Parser parser;

    cout << "--- Unary Operator Tests ---" << endl;

    assert(parser.Evaluate("-5") == -5);
    assert(parser.Evaluate("+5") == 5);

    assert(parser.Evaluate("-5 + 3") == -2);
    assert(parser.Evaluate("5 * -3") == -15);

    assert(parser.Evaluate("--5") == 5);
    assert(parser.Evaluate("---5") == -5);

    assert(parser.Evaluate("-(5 + 3)") == -8);
    assert(parser.Evaluate("5 * -(3 + 2)") == -25);
    assert(parser.Evaluate("-((2 + 3) * 4)") == -20);
    assert(parser.Evaluate("5 - -(2 + 3)") == 10);
    assert(parser.Evaluate("--(5 + 3)") == 8);

    cout << "Unary operator tests passed!" << endl;
}


// ==================================================
// 7. Invalid Expression Tests
// ==================================================

void TestInvalidExpressions() {
    Parser parser;

    cout << "--- Invalid Expression Tests ---" << endl;

    vector<string> invalidExpressions = {
        "5 +",
        "* 5",
        "5 + * 3",
        "(5 + 3",
        "5 + 3)",
        "()",
        "5 3",
        "5 + (3 * )",
        "5 + -",
        ""
    };

    for (const string& expression : invalidExpressions) {
        bool exceptionThrown = false;

        try {
            parser.Evaluate(expression);
        }
        catch (const exception&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);
    }

    cout << "Invalid expression tests passed!" << endl;
}


// ==================================================
// 8. Invalid Operand Tests
// ==================================================

void TestInvalidOperands() {
    Parser parser;

    cout << "--- Invalid Operand Tests ---" << endl;

    vector<string> invalidExpressions = {
        "hello + 5",
        "5 + abc",
        "3.2.1 + 4",
        "12abc + 5"
    };

    for (const string& expression : invalidExpressions) {
        bool exceptionThrown = false;

        try {
            parser.Evaluate(expression);
        }
        catch (const exception&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);
    }

    cout << "Invalid operand tests passed!" << endl;
}


// ==================================================
// 9. Invalid Unary Operator Tests
// ==================================================

void TestInvalidUnaryOperators() {
    Parser parser;

    cout << "--- Invalid Unary Operator Tests ---" << endl;

    vector<string> invalidExpressions = {
        "--",
        "-+",
        "+-",
        "++"
    };

    for (const string& expression : invalidExpressions) {
        bool exceptionThrown = false;

        try {
            parser.Evaluate(expression);
        }
        catch (const exception&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);
    }

    cout << "Invalid unary operator tests passed!" << endl;
}


// ==================================================
// 10. Parse Tests
// ==================================================

void TestParse() {
    Parser parser;
    Element* result = nullptr;

    cout << "--- Parse Tests ---" << endl;

    // -----------------------------------------
    // Basic integer expressions
    // -----------------------------------------

    result = parser.Parse("5 + 3");
    assert(result != nullptr);
    assert(result->Value() == 8);
    assert(!result->IsDouble());
    delete result;

    result = parser.Parse("10 - 4");
    assert(result->Value() == 6);
    assert(!result->IsDouble());
    delete result;

    result = parser.Parse("6 * 7");
    assert(result->Value() == 42);
    assert(!result->IsDouble());
    delete result;

    // -----------------------------------------
    // Operator precedence
    // -----------------------------------------

    result = parser.Parse("5 + 3 * 2");
    assert(result->Value() == 11);
    assert(!result->IsDouble());
    delete result;

    result = parser.Parse("20 / 5 + 3");
    assert(result->Value() == 7);
    assert(!result->IsDouble());
    delete result;

    // -----------------------------------------
    // Floating-point expressions
    // -----------------------------------------

    result = parser.Parse("5.5 + 2.5");
    assert(result->Value() == 8.0);
    assert(result->IsDouble());
    delete result;

    result = parser.Parse("10 / 4.0");
    assert(result->Value() == 2.5);
    assert(result->IsDouble());
    delete result;

    result = parser.Parse("3.5 * 2");
    assert(result->Value() == 7.0);
    assert(result->IsDouble());
    delete result;

    // -----------------------------------------
    // Parentheses
    // -----------------------------------------

    result = parser.Parse("(5 + 3) * 2");
    assert(result->Value() == 16);
    assert(!result->IsDouble());
    delete result;

    result = parser.Parse("5 * (3 + 2)");
    assert(result->Value() == 25);
    assert(!result->IsDouble());
    delete result;

    // -----------------------------------------
    // Unary operators
    // -----------------------------------------

    result = parser.Parse("-5 + 3");
    assert(result->Value() == -2);
    assert(!result->IsDouble());
    delete result;

    result = parser.Parse("-(5 + 3)");
    assert(result->Value() == -8);
    assert(!result->IsDouble());
    delete result;

    result = parser.Parse("--5");
    assert(result->Value() == 5);
    assert(!result->IsDouble());
    delete result;

    // -----------------------------------------
    // Mixed expressions
    // -----------------------------------------

    result = parser.Parse("5 + 2.5 * 2");
    assert(result->Value() == 10.0);
    assert(result->IsDouble());
    delete result;

    result = parser.Parse("-(2.5 + 1.5) * 2");
    assert(result->Value() == -8.0);
    assert(result->IsDouble());
    delete result;

    // -----------------------------------------
    // Invalid expressions
    // -----------------------------------------

    vector<string> invalidExpressions = {
        "5 +",
        "(5 + 3",
        "5 + * 3",
        "hello + 5",
        "5 3",
        "5 + (3 * )"
    };

    for (const string& expression : invalidExpressions) {
        bool exceptionThrown = false;

        try {
            result = parser.Parse(expression);
        }
        catch (const exception&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);
    }

    // -----------------------------------------
    // Repeated Parse calls
    // -----------------------------------------

    result = parser.Parse("10 + 5");
    assert(result->Value() == 15);
    delete result;

    result = parser.Parse("20 * 2");
    assert(result->Value() == 40);
    delete result;

    cout << "Parse tests passed!" << endl;
}


// ==================================================
// Main Test Runner
// ==================================================

int main() {

    TestToToken();
    TestPrecedence();
    TestApplyOperation();
    TestEvaluate();
    TestParentheses();
    TestUnaryOperators();
    TestInvalidExpressions();
    TestInvalidOperands();
    TestInvalidUnaryOperators();
    TestParse();

    cout << endl;
    cout << "All tests completed successfully!" << endl;

    return 0;
}
