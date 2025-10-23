#include <iostream>
#include "MathExpression.h"

int main()
{
    MathExpression expression("5 * sin(x) + sqrt((a + 3) / b) + 2^-10");
    expression["x"] = 100;
    expression["a"] = 4;
    expression["b"] = 7;
    //std::cout << expression.CheckedBrackets();
    expression.PostfixCreate();
    
    std::cout << expression.PostfixExpression() << "\n";
}   
