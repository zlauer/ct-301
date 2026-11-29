#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <utility>
#include <iosfwd>

#include "element.h"
#include "operation.h"

Operation::Operation(const std::string& element){
    this->fullStr = element;
    toToken();

}

Operation::Operation(const Element& leftElem, char op, const Element& rightElem){
    this->leftElem = leftElem.Clone();
    this->op = op;
    CheckOperator();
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

std::ostream& operator<<(std::ostream& os, const Operation& operation){
    os << "(" << operation.leftElem->Value() <<
        " " << operation.op << " " <<
        operation.rightElem->Value() << ")"
        << " = "
        << operation.Value();
    
    return os;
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

    CheckOperator();
    toElement(left, right);
}

void Operation::toElement(std::string left, std::string right){
    Element leftElement(left);
    Element rightElement(right);

    this->leftElem = leftElement.Clone();
    this->rightElem = rightElement.Clone();
}

void Operation::CheckOperator(){
    if(op != '+' &&
        op != '-' &&
        op != '*' &&
        op != '/' &&
        op != '%'){
            throw std::invalid_argument("Error: incorrect operator type");
        }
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
        if(rightElem->IntValue() == 0){
            std::cerr << "Error: cannot divide by zero." << std::endl;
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
        solution = leftElem->Value() + rightElem->Value();
        break;
    
    case '-':
        solution = leftElem->Value() - rightElem->Value();
        break;
    
    case '*':
        solution = leftElem->Value() * rightElem->Value();
        break;
    
    case '/':
        if(rightElem->Value() == 0.0){
            std::cerr << "Error: cannot divide by zero." << std::endl;
            exit(4);
        }
        solution = leftElem->Value() / rightElem->Value();
        break;
    
    case '%':
        std::cerr << "Error: cannot compute modulo on type Double." << std::endl;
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

