#include "structures.h"

#include <string>

bool is_valid_brackets(const std::string& s)
{
    int balance = 0;  // текущая префиксная сумма

    for (char ch : s)
    {
        if (ch == '(')
            ++balance;
        else if (ch == ')')
            --balance;
        else
            return false;

        if (balance < 0)
            return false;
    }

    return balance == 0;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 5: Баланс скобок через префиксные суммы" << std::endl;

    std::vector<std::string> tests = {
        "()",
        "(())",
        "(()())",
        ")(",
        "(()",
        "())(",
        ""
    };

    for (const std::string& s : tests)
    {
        std::cout << "\"" << s << "\" -> "
                  << (is_valid_brackets(s) ? "корректно" : "некорректно") << std::endl;
    }

    return 0;
}


