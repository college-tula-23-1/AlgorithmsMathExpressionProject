#include <iostream>
#include "MathExpression.h"

int main()
{
    MathExpression expression("({})");
    std::cout << expression.CheckedBrackets();
}
