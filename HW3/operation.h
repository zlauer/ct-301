#ifndef OPERATION_H_INCLUDED
#define OPERATION_H_INCLUDED

#include "element.h"

class Operation : public Element{
    private:
        Element* leftElem = nullptr;
        char op = '\0';
        Element* rightElem = nullptr;
        std::string fullStr;
        Element solution;

           /* HELPER FUNCTIONS */

        void toToken();
        void toElement(std::string left, std::string right);
        void CheckOperator();

    public:
        Operation() = default;
        Operation(const std::string& element);
        Operation(const Element& leftElem, char op, const Element& rightElem);
        Operation(const Operation& other);
        Operation& operator=(Operation);
        ~Operation() override;

        double Value() const override;
        int IntValue() const override;
        double DoubleValue() const override;
        bool IsDouble() const override;
        Element* Clone() const override;
};

#endif