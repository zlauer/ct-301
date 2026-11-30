#ifndef EXCEPTIONS_H_INCLUDED
#define EXCEPTIONS_H_INCLUDED

class Exceptions{
    public:
    /*
    InvalidElement - Inherits from std::invalid_argument, is thrown when encountering invalid elements
    InvalidOperator - Inherits from std::invalid_argument, is thrown when parsing invalid operator
    DivideByZeroError - Inherits from std::domain_error, is thrown when division or modulo by zero is attempted
    ModuloByDoubleError - Inherits from std::domain_error, is thrown when modulo with doubles is attempted
    If equation structural errors are encountered then InvalidEquationStructure exception should be throw. These errors could include things such as
    unbalanced or missing parentheses (e.g. "( 2 * 7" or ") 45 + 9 (" )
    insufficient elements for an operator (e.g. " / 67" or "82 -  % 3.4" )
    or too many remaining elements at the end of evaluation (e.g. "3 - 7 + 8.6 42" ) 
    */

    
};

#endif