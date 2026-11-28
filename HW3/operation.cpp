#include <iostream>
#include <cstdlib>
#include "element.h"
#include "operation.h"

using namespace std;

/*
    Operation(const string& element) - Parses a 3-token equation string (e.g. "4.6 - 99")
        Throws InvalidElement if fewer than 3 tokens are present, or if the string has excess trailing variables
        Throws InvalidOperator if the operator is invalid
        Note: ensure that there are no memory leaks if the Element creation fails midway
        to do: 
        -break into tokens by delimeter(a space) (toToken(string&)?)
            --> toElement?
        -convert into correct types(of type Element and char)(Operation(Element&, char, Element&))
            (i think this would work? thereby loads the correct type )
        -load into 
*/
Operation::Operation(const std::string& element){
    this->fullStr = element;
    toToken();

}

Operation::Operation(const Element& leftElem, char op, const Element& rightElem){
    this->leftElem = leftElem.Clone();
    this->op = op;
    this->rightElem = rightElem.Clone();

}


// documentation of help found at HW3/doc.md
Operation::Operation(const Operation& other) : Element(other){
    this->leftElem = other.leftElem->Clone();
    this->op = other.op;
    this->rightElem = other.rightElem->Clone();
}

Operation::~Operation() {
    delete leftElem;
    delete rightElem;
}

Operation& Operation::operator=(Operation other){
    using std::swap;

    swap(static_cast<Element&>(*this),
         static_cast<Element&>(other));

    swap(leftElem, other.leftElem);
    swap(op, other.op);
    swap(rightElem, other.rightElem);
    swap(solution, other.solution);
    swap(fullStr, other.fullStr);

    return *this;
}

void Operation::toToken(){

    std::string left;
    std::string right;

    size_t firstSpace = fullStr.find(' ');

    if (firstSpace == std::string::npos) {
        throw std::invalid_argument("Invalid expression.");
    }

    size_t secondSpace = fullStr.find(' ', firstSpace + 1);

    if (secondSpace == std::string::npos) {
        throw std::invalid_argument("Invalid expression.");
    }

    left = fullStr.substr(0, firstSpace);
    op = fullStr.at(firstSpace + 1);
    right = fullStr.substr(secondSpace + 1);

    toElement(left, right);
}

void Operation::toElement(string left, string right){
    Element leftElement(left);
    Element rightElement(right);

    this->leftElem = leftElement.Clone();
    this->rightElem = rightElement.Clone();
}

// the idea here seems to be to call the appropriate evaluation function depending on type
double Operation::Value() const{
    if(IsDouble() == true){
        return DoubleValue();
    }
    return IntValue();

}

/* CALCULATION FUNCTIONS */
//  integer arithmetic
int Operation::IntValue() const{
    int solution = 0;
    switch (op)
    {
    case '+':
        solution = leftElem->IntValue() + rightElem->IntValue();
        break;
    
    case '-':
        solution = leftElem->IntValue() - rightElem->IntValue();
        break;
    
    case '*':
        solution = leftElem->IntValue() * rightElem->IntValue();
        break;
    
    case '/':
        if(leftElem->IntValue() == 0){
            std::cerr << "Error: cannot divide by zero." << endl;
            exit(4);
        }
        solution = leftElem->IntValue() / rightElem->IntValue();
        break;
    
    case '%':
        solution = leftElem->IntValue() % rightElem->IntValue();
        break; 
    default:
        break;
    }
    return solution;
}


//  double arithmetic
double Operation::DoubleValue() const{
    double solution = 0.0;
    switch (op)
    {
    case '+':
        solution = leftElem->DoubleValue() + rightElem->DoubleValue();
        break;
    
    case '-':
        solution = leftElem->DoubleValue() - rightElem->DoubleValue();
        break;
    
    case '*':
        solution = leftElem->DoubleValue() * rightElem->DoubleValue();
        break;
    
    case '/':
        if(leftElem->DoubleValue() == 0.0){
            std::cerr << "Error: cannot divide by zero." << endl;
            exit(4);
        }
        solution = leftElem->DoubleValue() / rightElem->DoubleValue();
        break;
    
    case '%':
        std::cerr << "Error: cannot compute modulo on type Double." << endl;
        exit(4);
        break; 
    default:
        break;
    }
    return solution;
}

bool Operation::IsDouble() const{
    if(leftElem->type_ == ElementType::INT && rightElem->type_ == ElementType::INT){
        return false;
    }
    return true;
}
/*
    i think it would make sense for this implementation to be different than Element's
    bc we're working with Element's to begin with
*/

Element* Operation::Clone() const{
    return new Operation(*this);
}

