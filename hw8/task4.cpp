#include "structures.h"

int find_pivot(const std::vector<int>& arr)
{
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;

    while (left < right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] > arr[right])
            left = mid + 1;  // минимум правее mid
        else
            right = mid;     // минимум в [left, mid]
    }

    return left;
}

// Через префиксные суммы: точка поворота там, где приращение суммы падает.
int find_pivot_prefix(const std::vector<int>& arr)
{
        std::vector<long long> prefix = build_prefix_sums(arr);

    for (int i = 1; i < static_cast<int>(arr.size()); ++i)
    {
        long long prev_step = prefix[i] - prefix[i - 1];      // = arr[i-1]
        long long curr_step = prefix[i + 1] - prefix[i];      // = arr[i]
        if (curr_step < prev_step)
            return i;
    }

    return 0;  // массив не повёрнут
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 4: Индекс поворота массива" << std::endl;

    std::vector<int> arr = {4, 5, 6, 7, 0, 1, 2};
    std::cout << "Массив: ";
    print_array(arr);
    std::cout << std::endl;
    std::cout << "Точка поворота (бинарный поиск): " << find_pivot(arr) << std::endl;
    std::cout << "Точка поворота (через префиксные суммы): "
              << find_pivot_prefix(arr) << std::endl;

    std::vector<int> arr2 = {11, 13, 15, 17};
    std::cout << "\nМассив без поворота: ";
    print_array(arr2);
    std::cout << std::endl;
    std::cout << "Точка поворота (бинарный поиск): " << find_pivot(arr2) << std::endl;

    return 0;
}

