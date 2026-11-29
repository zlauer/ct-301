
#include <iostream>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>

#include "element.h"
#include "operation.h"

// Helper function for testing invalid expressions
void testInvalidExpression(const std::string& expression) {
    try {
        Operation invalid(expression);

        std::cerr << "FAILED: Accepted invalid expression: "
                  << expression << std::endl;

        std::abort();
    }
    catch (const std::invalid_argument&) {
        std::cout << "Passed: Rejected \"" << expression << "\""
                  << std::endl;
    }
}

int main() {

    std::cout << "Starting Operation tests...\n" << std::endl;

    Element first(10);
    Element second(5);

    // TEST 1: Element constructor and addition
    Operation addition(first, '+', second);
    assert(addition.Value() == 15);

    std::cout << "Test 1 passed: Element constructor and addition" << std::endl;


    // TEST 2: String constructor
    Operation subtraction("10 - 5");
    assert(subtraction.Value() == 5);

    std::cout << "Test 2 passed: String constructor" << std::endl;


    // TEST 3: Copy constructor
    Operation original(first, '*', second);
    Operation copied(original);

    assert(copied.Value() == 50);

    std::cout << "Test 3 passed: Copy constructor" << std::endl;


    // TEST 4: Assignment operator
    Operation assigned;
    assigned = original;

    assert(assigned.Value() == 50);

    std::cout << "Test 4 passed: Assignment operator" << std::endl;


    // TEST 5: Clone
    Element* cloned = original.Clone();

    assert(cloned != nullptr);
    assert(cloned->Value() == 50);

    std::cout << "Test 5 passed: Clone" << std::endl;

    delete cloned;


    // TEST 6: Floating-point arithmetic
    Element decimal(10.5);
    Element whole(2);

    Operation multiplication(decimal, '*', whole);

    assert(std::abs(multiplication.Value() - 21.0) < 1e-9);

    std::cout << "Test 6 passed: Floating-point arithmetic" << std::endl;


    // TEST 7: Self-assignment
    original = original;

    assert(original.Value() == 50);

    std::cout << "Test 7 passed: Self-assignment" << std::endl;


    // TEST 8: Double + integer
    Element decimalLeft(10.5);
    Element integerRight(2);

    Operation mixedOne(decimalLeft, '+', integerRight);

    assert(std::abs(mixedOne.Value() - 12.5) < 1e-9);

    std::cout << "Test 8 passed: Double + integer" << std::endl;


    // TEST 9: Integer + double
    Element integerLeft(10);
    Element decimalRight(2.5);

    Operation mixedTwo(integerLeft, '+', decimalRight);

    assert(std::abs(mixedTwo.Value() - 12.5) < 1e-9);

    std::cout << "Test 9 passed: Integer + double" << std::endl;


    // TEST 10: Subtraction
    Operation subtractionTest(first, '-', second);

    assert(subtractionTest.Value() == 5);

    std::cout << "Test 10 passed: Subtraction" << std::endl;


    // TEST 11: Division
    Element ten(10);
    Element two(2);

    Operation divisionTest(ten, '/', two);

    assert(divisionTest.Value() == 5);

    std::cout << "Test 11 passed: Division" << std::endl;


    // TEST 12: Modulo
    Element eleven(11);
    Element three(3);

    Operation moduloTest(eleven, '%', three);

    assert(moduloTest.Value() == 2);

    std::cout << "Test 12 passed: Modulo" << std::endl;


    // TEST 13: Deep copy
    Operation originalOperation(first, '+', second);
    Operation deepCopy(originalOperation);

    // Assign a different expression to the original
    Element newLeft(100);
    Element newRight(5);

    Operation replacement(newLeft, '*', newRight);

    originalOperation = replacement;

    assert(originalOperation.Value() == 500);
    assert(deepCopy.Value() == 15);

    std::cout << "Test 13 passed: Deep copy" << std::endl;


    // TEST 14: Missing operand
    testInvalidExpression("10 +");


    // TEST 15: Invalid operator
    testInvalidExpression("10 & 5");


    // TEST 16: Invalid numeric operand
    testInvalidExpression("hello + 5");


    std::cout << "\nAll Operation tests passed!" << std::endl;

    return 0;
}
