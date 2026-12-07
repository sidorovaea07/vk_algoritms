#include "structures.h"

long long max_sum_naive(const std::vector<int>& arr, int k)
{
    const int n = static_cast<int>(arr.size());
    long long best = 0;

    for (int i = 0; i + k <= n; ++i)
    {
        long long sum = 0;
        for (int j = i; j < i + k; ++j)
            sum += arr[j];
        if (i == 0 || sum > best)
            best = sum;
    }

    return best;
}

long long max_sum_prefix(const std::vector<int>& arr, int k)
{
    if (k <= 0 || k > static_cast<int>(arr.size()))
        return 0;

    std::vector<long long> prefix = build_prefix_sums(arr);
    long long best = prefix[k] - prefix[0];  // первое окно

    for (int i = 1; i + k < static_cast<int>(prefix.size()); ++i)
    {
        long long window_sum = prefix[i + k] - prefix[i];
        if (window_sum > best)
            best = window_sum;
    }

    return best;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 1: Максимальная сумма подмассива длины k" << std::endl;

    std::vector<int> arr = {2, 1, 5, 1, 3, 2};
    int k = 3;

    std::cout << "Массив: ";
    print_array(arr);
    std::cout << ", k = " << k << std::endl;

    std::cout << "Префиксные суммы: ";
    print_prefix_sums(build_prefix_sums(arr));
    std::cout << std::endl;

    std::cout << "Максимальная сумма окна (через префиксы): "
              << max_sum_prefix(arr, k) << std::endl;
    std::cout << "Проверка полным перебором: "
              << max_sum_naive(arr, k) << std::endl;

    return 0;
}

