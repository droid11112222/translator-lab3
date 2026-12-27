#include "translator.h"

#include <iostream>
#include <string>

int main()
{
    std::string expression;
    std::cout << "Enter an arithmetic expression: ";
    while (std::getline(std::cin, expression))
    {
        try
        {
            std::cout << "Postfix form: " << Translator::toPostfix(expression) << '\n';
            std::cout << "Value: " << Translator::evaluate(expression) << '\n';
        }
        catch (const TranslatorError& error)
        {
            std::cout << "Error: " << error.what() << '\n';
        }
        std::cout << "Enter an arithmetic expression: ";
    }
    return 0;
}
