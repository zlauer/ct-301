#include <iostream>
#include <cstdlib>
#include "element.h"


/*    OVERLOADED OPERATORS     */


/*  ADDITION    */

    // Element + double
    Element operator+(const Element& lhs, const double& rhs){
        if(lhs.type_ == ElementType::INT){
            return Element(lhs.intValue + rhs);
        }
        else if(lhs.type_ == ElementType::DOUBLE){
            return Element(lhs.DoubleValue() + rhs);
        }
        else {
            throw std::invalid_argument("Invalid Element Addition.");
        }
    }
    
    // Element + int -- ASKED FOR HELP W THIS. citation found on HW3/doc.md
    Element operator+(const Element& lhs, const int& rhs) {
        if (lhs.type_ == ElementType::INT) {
            return Element(lhs.IntValue() + rhs);
        }
        else if (lhs.type_ == ElementType::DOUBLE) {
            return Element(lhs.DoubleValue() + rhs);
        }
        else {
            throw std::invalid_argument("Invalid Element addition");
        }
}
    
    // double + element
    Element operator+(const double& lhs, const Element& rhs){
        return rhs + lhs;
    }
   
    // int + element
    Element operator+(const int& lhs, const Element& rhs){
        return rhs + lhs;
    }

    // Element + element
    Element operator+(const Element& lhs, const Element& rhs){
        if(lhs.type_ == ElementType::STRING || lhs.type_ == ElementType::NONE){
            std::cerr << "Error: incorrect types.";
            exit(3);
        }
        else if(rhs.type_ == ElementType::STRING || rhs.type_ == ElementType::NONE){
            std::cerr << "Error: incorrect types.";
            exit(3);
            /* COME BACK AND EDIT THESE CODES!!!! */
        }
        else if(lhs.type_ == ElementType::INT && rhs.type_ == ElementType::INT){
            return Element(lhs.IntValue() + rhs.IntValue()); 
        }
        return Element(lhs.Value() + rhs.Value());
    }


/*  SUBTRACTION    */
    // Element - double
    Element operator-(const Element& lhs, const double& rhs){
         if(lhs.type_ == ElementType::INT){
            return Element(lhs.intValue - rhs);
        }
        else if(lhs.type_ == ElementType::DOUBLE){
            return Element(lhs.DoubleValue() - rhs);
        }
        else {
            throw std::invalid_argument("Invalid Element Subtraction.");
        }
    }
    
    // Element - int
    Element operator-(const Element& lhs, const int& rhs){
        if (lhs.type_ == ElementType::INT) {
            return Element(lhs.IntValue() - rhs);
        }
        else if (lhs.type_ == ElementType::DOUBLE) {
            return Element(lhs.DoubleValue() - rhs);
        }
        else {
            throw std::invalid_argument("Invalid Element - int subtraction");
        }
    }
    
    // double - element
    Element operator-(const double& lhs, const Element& rhs){
        if(rhs.type_ == ElementType::DOUBLE){
            return Element(lhs - rhs.DoubleValue());
        }
        else if(rhs.type_ == ElementType::INT){
            return Element(lhs - rhs.IntValue());
        } else {
            throw std::invalid_argument("Invalid Element subtraction");
        }
    }
   
    // int - element
    Element operator-(const int& lhs, const Element& rhs){
        if(rhs.type_ == ElementType::INT){
            return Element(lhs - rhs.IntValue());
        }
        else if(rhs.type_ == ElementType::DOUBLE){
            return Element(lhs - rhs.DoubleValue());
        } else {
            throw std::invalid_argument("Invalid Element subtraction");
        }
    }

     // Element - Element
    Element operator-(const Element& lhs, const Element& rhs){
        if(lhs.type_ == ElementType::STRING || lhs.type_ == ElementType::NONE){
            std::cerr << "Error: incorrect types.";
            exit(3);
        }
        else if(rhs.type_ == ElementType::STRING || rhs.type_ == ElementType::NONE){
            std::cerr << "Error: incorrect types.";
            exit(3);
            /* COME BACK AND EDIT THESE CODES!!!! */
        }
        else if(lhs.type_ == ElementType::INT && rhs.type_ == ElementType::INT){
            return Element(lhs.IntValue() - rhs.IntValue()); 
        }
        return Element(lhs.Value() - rhs.Value());
    }


/*  MULTIPLY    */
    // Element * double
    Element operator*(const Element& lhs, const double& rhs){
    if(lhs.type_ == ElementType::INT){
        return Element(lhs.IntValue() * rhs);
    }
    else if(lhs.type_ == ElementType::DOUBLE){
        return Element(lhs.DoubleValue() * rhs);
    }
    else {
        throw std::invalid_argument("Invalid Element Multiplication.");
    }
}

    // Element * int
    Element operator*(const Element& lhs, const int& rhs){
    if(lhs.type_ == ElementType::DOUBLE){
        return Element(lhs.DoubleValue() * rhs);
    }
    else if(lhs.type_ == ElementType::INT){
        return Element(lhs.IntValue() * rhs);
    }
    else {
        throw std::invalid_argument("Invalid Element Multiplication.");
    }
}

    // double * element
    Element operator*(const double& lhs, const Element& rhs){
        return rhs * lhs;
    }

    // int * element
    Element operator*(const int& lhs, const Element& rhs){
        return rhs * lhs;
    }

    // element * element
     Element operator*(const Element& lhs, const Element& rhs){
        if(lhs.type_ == ElementType::STRING || lhs.type_ == ElementType::NONE){
            std::cerr << "Error: incorrect types.";
            exit(3);
        }
        else if(rhs.type_ == ElementType::STRING || rhs.type_ == ElementType::NONE){
            std::cerr << "Error: incorrect types.";
            exit(3);
            /* COME BACK AND EDIT THESE CODES!!!! */
        }
        else if(lhs.type_ == ElementType::INT && rhs.type_ == ElementType::INT){
            return Element(lhs.IntValue() * rhs.IntValue()); 
        }
        return Element(lhs.Value() * rhs.Value());
    }

/*  DIVISION  : i recieved help in this section. documentation can be found in HW3/doc.md  */

// Element / double
Element operator/(const Element& lhs, const double& rhs){
    if(rhs == 0.0){
        exit(2);
    }

    if(lhs.type_ == ElementType::INT){
        return Element(lhs.IntValue() / rhs);
    }
    else if(lhs.type_ == ElementType::DOUBLE){
        return Element(lhs.DoubleValue() / rhs);
    }
    else {
        throw std::invalid_argument("Invalid Element Division.");
    }
}

// Element / int
Element operator/(const Element& lhs, const int& rhs){
    if(rhs == 0){
        exit(2);
    }

    if(lhs.type_ == ElementType::INT){
        return Element(lhs.IntValue() / rhs);
    }
    else if(lhs.type_ == ElementType::DOUBLE){
        return Element(lhs.DoubleValue() / rhs);
    }
    else {
        throw std::invalid_argument("Invalid Element Division.");
    }
}

// double / Element
Element operator/(const double& lhs, const Element& rhs){
    if(rhs.type_ == ElementType::INT){
        if(rhs.IntValue() == 0){
            exit(2);
        }
        return Element(lhs / rhs.IntValue());
    }
    else if(rhs.type_ == ElementType::DOUBLE){
        if(rhs.DoubleValue() == 0.0){
            exit(2);
        }
        return Element(lhs / rhs.DoubleValue());
    }
    else {
        throw std::invalid_argument("Invalid Element Division.");
    }
}

// int / Element
Element operator/(const int& lhs, const Element& rhs){
    if(rhs.type_ == ElementType::INT){
        if(rhs.IntValue() == 0){
            exit(2);
        }
        return Element(lhs / rhs.IntValue());
    }
    else if(rhs.type_ == ElementType::DOUBLE){
        if(rhs.DoubleValue() == 0.0){
            exit(2);
        }
        return Element(static_cast<double>(lhs) / rhs.DoubleValue());
    }
    else {
        throw std::invalid_argument("Invalid Element Division.");
    }
}

//Element / Element
Element operator/(const Element& lhs, const Element& rhs){
    if(rhs.Value() == 0){
        exit(2);
    }

    if(lhs.type_ == ElementType::NONE || lhs.type_ == ElementType::STRING){
        throw std::invalid_argument("Invalid Element Divison");
    }

    else if(lhs.type_ == ElementType::INT && rhs.type_ == ElementType::INT){
        return Element(lhs.IntValue() / rhs.IntValue());
    }
        return Element(lhs.Value() / rhs.Value());
}

/*  MODULO    */

// Element % double
Element operator%(const Element& lhs, const double& rhs){
    if(lhs.IntValue() == 0){
        exit(2);
    }
    if(rhs == 0){
        exit(2);
    }
    exit(2);
}

// Element % int
Element operator%(const Element& lhs, const int& rhs){
    if(rhs == 0){
        exit(2);
    }

    if(lhs.type_ == ElementType::INT){
        return Element(lhs.IntValue() % rhs);
    }
    else {
        exit(2);
    }
}

// double % Element
Element operator%(const double& lhs, const Element& rhs){
    if(lhs == 0){
        exit(2);
    }
    if(rhs.IntValue() == 0){
        exit(2);
    }
    exit(2);
}

// int % Element
Element operator%(const int& lhs, const Element& rhs){
    if(rhs.type_ == ElementType::INT){
        if(rhs.IntValue() == 0){
            exit(2);
        }
        return Element(lhs % rhs.IntValue());
    }
    else {
        exit(2);
    }
}

// Element % Element
// int % Element
Element operator%(const Element& lhs, const Element& rhs){
    if(rhs.type_ == ElementType::INT){
        if(rhs.IntValue() == 0){
            exit(2);
        }
        return Element(lhs % rhs.IntValue());
    }
    else {
        exit(2);
    }
}


Element::Element(int newInt){
    this->intValue = newInt;
    this->type_ = ElementType::INT;
}

Element::Element(double newDouble){
    this->doubleValue = newDouble;
    this->type_ = ElementType::DOUBLE;

}


Element::Element(const std::string& newVal) {
    this->strVal = newVal;

    std::size_t processed = 0;

    try {
        int value = std::stoi(newVal, &processed);

        if (processed == newVal.length()) {
            this->intValue = value;
            this->type_ = ElementType::INT;
            return;
        }
    }
    catch (const std::invalid_argument&) {
        // Not an integer. We'll try converting it to a double.
    }
    processed = 0;

    try {
        double value = std::stod(newVal, &processed);

        if (processed == newVal.length()) {
            this->doubleValue = value;
            this->type_ = ElementType::DOUBLE;
            return;
        }
    }
    catch (const std::invalid_argument&) {
        // Neither conversion worked.
    }

    throw std::invalid_argument("Invalid numeric operand: " + newVal);
}


// in creating this I think? this is how Clone() is supposed to work?
Element* Element::Clone() const{
    return new Element(*this);
}

double Element::Value() const{
    if(this->type_ == ElementType::DOUBLE){
        return DoubleValue();
    }
    return IntValue();
}

double Element::DoubleValue() const{
    return this->doubleValue;
}

int Element::IntValue() const{
    return this->intValue;
}

bool Element::IsDouble() const{
   return type_ == ElementType::DOUBLE;
}
// i might need to come back to tis to add more functionality differences...

void Element::Value(double newVal){
    if(this->type_ == ElementType::DOUBLE){
        this->doubleValue = newVal;

    } else if(this->type_ == ElementType::INT){
        this->intValue = static_cast<int>(newVal);
    }
}

void Element::changeType(){
    if(type_ == ElementType::DOUBLE){
        type_ = ElementType::INT;     

    }
    else {
        type_ = ElementType::DOUBLE; 
    }

}

