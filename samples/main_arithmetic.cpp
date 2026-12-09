// реализация пользовательского приложения

// Разрешены только переменные x, y, z 
// Также добавлена поддержка функций sin(x), cos(x), tg(x)

#include <iostream>
#include "arithmetic.h"

int main() {

    std::string expr;
    std::cout << "Enter arithmetic expression: ";
    std::getline(std::cin, expr);
    std::cout<< std::endl;
    try {
        TArithmetic arit(expr);
       
        std::cout << "Infix form: " << arit.GetInfix() << std::endl;
        std::cout << "Postfix form: " << arit.GetPostfix() << std::endl;

        std::map<char, double> vars;
        double val;

        std::cout << "Enter variable values (enter 0 if absent): " << std::endl;
        
        std::cout << "x = "; std::cin >> val; vars['x'] = val;
        std::cout << "y = "; std::cin >> val; vars['y'] = val;
        std::cout << "z = "; std::cin >> val; vars['z'] = val;

        double result = arit.Calculate(vars);
        std::cout << "Result: " << result << std::endl;

    } 
    catch (const TArithmeticError& e) {
        std::cerr << "ERROR at position " << e.pos << ": " << e.what() << "std::endl";
        std::cerr << expr << std::endl;
        std::cerr << std::string(e.pos, ' ') << "^" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Unknown error: " << e.what() << std::endl;
    }

    return 0;
}
