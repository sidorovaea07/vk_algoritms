#include "structures.h"

#include <algorithm>

int longest_equal_zeros_ones(const std::vector<int>& binary)
{
    std::unordered_map<int, int> first_seen;  // префикс -> первый индекс
    first_seen[0] = 0;  // пустой префикс до начала массива

    int prefix = 0;
    int best = 0;

    for (int i = 0; i < static_cast<int>(binary.size()); ++i)
    {
        // 0 -> -1, 1 -> +1
        prefix += (binary[i] == 1) ? 1 : -1;

        auto it = first_seen.find(prefix);
        if (it != first_seen.end())
        {
            // Такой префикс уже был: между позициями сумма равна 0
            best = std::max(best, i + 1 - it->second);
        }
        else
        {
            // Запоминаем первое вхождение, чтобы потом получить максимальную длину
            first_seen[prefix] = i + 1;
        }
    }

    return best;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 3: Максимальная длина подмассива с равным числом 0 и 1" << std::endl;

    std::vector<int> a = {0, 1, 0, 1, 1, 0, 0};
    std::cout << "Массив: ";
    print_array(a);
    std::cout << std::endl;
    std::cout << "Максимальная длина: " << longest_equal_zeros_ones(a) << std::endl;

    std::vector<int> b = {0, 0, 1, 0, 1, 0, 1, 1};
    std::cout << "\nМассив ";
    print_array(b);
    std::cout << std::endl;
    std::cout << "Максимальная длина: " << longest_equal_zeros_ones(b) << std::endl;

    return 0;
}
