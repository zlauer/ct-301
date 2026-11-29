
#include <iostream>
#include <fstream>
#include <string>
#include <memory>
#include <exception>

#include "element.h"
#include "parser.h"

using namespace std;


// Evaluates one expression and displays its result.
void evaluateExpression(Parser& parser, const string& expression) {

    try {

        // Parse() returns a dynamically allocated Element.
        // unique_ptr automatically deletes it when it goes out of scope.
        unique_ptr<Element> result(parser.Parse(expression));

        // Preserve the result's original numeric type when displaying it.
        if (result->IsDouble()) {
            cout << expression << " = "
                 << result->DoubleValue() << endl;
        }
        else {
            cout << expression << " = "
                 << result->IntValue() << endl;
        }

    }
    catch (const exception& error) {
        cerr << "Error evaluating expression: "
             << error.what() << endl;
    }
}


// Reads a file and evaluates each line as a separate expression.
void openFile(const string& fileName, Parser& parser) {

    ifstream inFS(fileName);

    if (!inFS.is_open()) {
        cerr << "Error: could not open file "
             << fileName << "." << endl;
        return;
    }

    string fileLine;

    while (getline(inFS, fileLine)) {

        // Each line is passed through the same parser.
        evaluateExpression(parser, fileLine);

    }

    if (inFS.bad()) {
        cerr << "Error reading file." << endl;
    }

    inFS.close();
}


// Combines command-line arguments into one expression.
string buildExpression(int count, char* arguments[]) {

    string expression;

    for (int i = 1; i < count; i++) {

        expression += arguments[i];

        if (i < count - 1) {
            expression += " ";
        }
    }

    return expression;
}


int main(int argc, char* argv[]) {

    if (argc < 2) {
        cerr << "Error: Not enough arguments entered." << endl;
        return 1;
    }

    Parser parser;

    // File mode: calculator -f filename
    if (string(argv[1]) == "-f") {

        if (argc != 3) {
            cerr << "Usage: calculator -f filename" << endl;
            return 1;
        }

        openFile(argv[2], parser);
    }

    // Expression mode: all other arguments form an expression.
    else {

        string expression = buildExpression(argc, argv);

        evaluateExpression(parser, expression);
    }

    return 0;
}
