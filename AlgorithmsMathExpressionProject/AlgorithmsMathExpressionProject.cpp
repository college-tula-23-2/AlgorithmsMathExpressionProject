#include <iostream>
#include "MathExpression.h"

int main()
{
    MathExpression expression("(-5 + 17) * -a");
    expression["x"] = 3.14 / 6;
    expression["a"] = 4;
    expression["b"] = 7;
    //std::cout << expression.CheckedBrackets();
    expression.PostfixCreate();
    
    std::cout << expression.PostfixExpression() << "\n";
    std::cout << expression.PostficCalculate() << "\n";
}   
