
#include <iostream>
#include <cassert>
#include <string>
#include <vector>
#include <stdexcept>

#include "parser.h"

using namespace std;


// --------------------------------------------------
// Helper function: Test invalid expressions
// --------------------------------------------------

void TestInvalidExpression(Parser& parser, const string& expression)
{
    cout << "Testing invalid expression: \""
         << expression << "\"..." << endl;

    bool exceptionThrown = false;

    try {
        parser.Evaluate(expression);
    }
    catch (const runtime_error& error) {
        exceptionThrown = true;

        cout << "Exception caught: "
             << error.what() << endl;
    }

    assert(exceptionThrown);

    cout << "Invalid expression test passed!" << endl;
}


// --------------------------------------------------
// Main test program
// --------------------------------------------------

int main()
{
    Parser parser;


    // --------------------------------------------------
    // Test ToToken()
    // --------------------------------------------------

    cout << "Testing ToToken()..." << endl;

    vector<string> tokens = parser.ToToken("12+5*3");

    assert(tokens.size() == 5);
    assert(tokens[0] == "12");
    assert(tokens[1] == "+");
    assert(tokens[2] == "5");
    assert(tokens[3] == "*");
    assert(tokens[4] == "3");

    cout << "ToToken() passed!" << endl;


    // --------------------------------------------------
    // Test Precedence()
    // --------------------------------------------------

    cout << "Testing Precedence()..." << endl;

    assert(parser.Precedence("+") == 1);
    assert(parser.Precedence("-") == 1);
    assert(parser.Precedence("*") == 2);
    assert(parser.Precedence("/") == 2);
    assert(parser.Precedence("%") == 2);
    assert(parser.Precedence("invalid") == -1);

    cout << "Precedence() passed!" << endl;


    // --------------------------------------------------
    // Test ApplyOperation()
    // --------------------------------------------------

    cout << "Testing ApplyOperation()..." << endl;

    Element lhs(10);
    Element rhs(5);

    Element addition = parser.ApplyOperation(lhs, rhs, '+');
    assert(addition.Value() == 15);

    Element subtraction = parser.ApplyOperation(lhs, rhs, '-');
    assert(subtraction.Value() == 5);

    Element multiplication = parser.ApplyOperation(lhs, rhs, '*');
    assert(multiplication.Value() == 50);

    Element division = parser.ApplyOperation(lhs, rhs, '/');
    assert(division.Value() == 2);

    cout << "Integer arithmetic passed!" << endl;


    // --------------------------------------------------
    // Test floating-point arithmetic
    // --------------------------------------------------

    cout << "Testing floating-point arithmetic..." << endl;

    Element doubleLhs(5.5);
    Element doubleRhs(2.5);

    Element doubleResult =
        parser.ApplyOperation(doubleLhs, doubleRhs, '+');

    assert(doubleResult.IsDouble());
    assert(doubleResult.Value() == 8.0);

    cout << "Floating-point tests passed!" << endl;


    // --------------------------------------------------
    // Test Evaluate()
    // --------------------------------------------------

    cout << "Testing Evaluate()..." << endl;

    cout << "Testing 5+3..." << endl;
    assert(parser.Evaluate("5+3") == 8);

    cout << "Testing 10-4..." << endl;
    assert(parser.Evaluate("10-4") == 6);

    cout << "Testing 6*7..." << endl;
    assert(parser.Evaluate("6*7") == 42);

    cout << "Testing 20/4..." << endl;
    assert(parser.Evaluate("20/4") == 5);

    cout << "Testing 12+5*3..." << endl;
    assert(parser.Evaluate("12+5*3") == 27);

    cout << "Testing 20-6/2..." << endl;
    assert(parser.Evaluate("20-6/2") == 17);

    cout << "Testing 10+5-3..." << endl;
    assert(parser.Evaluate("10+5-3") == 12);

    cout << "Testing 2*3+4*5..." << endl;
    assert(parser.Evaluate("2*3+4*5") == 26);

    cout << "Evaluate() passed!" << endl;


    // --------------------------------------------------
    // Test invalid expressions
    // --------------------------------------------------

    cout << "\nTesting invalid expressions..." << endl;

    TestInvalidExpression(parser, "5+");
    TestInvalidExpression(parser, "+5");
    TestInvalidExpression(parser, "5++3");
    TestInvalidExpression(parser, "");
    TestInvalidExpression(parser, "5 3");
    TestInvalidExpression(parser, "5/0");
    TestInvalidExpression(parser, "10%0");

    cout << "Invalid expression tests completed!" << endl;


    // --------------------------------------------------
    // All tests completed
    // --------------------------------------------------

    cout << "\nAll parser tests passed!" << endl;

    return 0;
}
