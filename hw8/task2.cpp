#include "structures.h"

int subarray_sum_naive(const std::vector<int>& nums, int k)
{
    const int n = static_cast<int>(nums.size());
    int count = 0;

    for (int i = 0; i < n; ++i)
    {
        long long sum = 0;
        for (int j = i; j < n; ++j)
        {
            sum += nums[j];
            if (sum == k)
                ++count;
        }
    }

    return count;
}

int subarray_sum_equals_k(const std::vector<int>& nums, int k)
{
    std::unordered_map<long long, int> seen;
    seen[0] = 1;  // пустая префиксная сумма встретилась один раз

    long long prefix = 0;
    int count = 0;

    for (int value : nums)
    {
        prefix += value;
        // Сколько подмассивов заканчивается здесь и даёт сумму k
        auto it = seen.find(prefix - k);
        if (it != seen.end())
            count += it->second;

        seen[prefix]++;  // регистрируем текущий префикс
    }

    return count;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 2: Subarray Sum Equals K" << std::endl;

    std::vector<int> nums = {1, 1, 1};
    int k = 2;

    std::cout << "Массив: ";
    print_array(nums);
    std::cout << ", k = " << k << std::endl;
    std::cout << "Количество подмассивов с суммой k (хеш-таблица): "
              << subarray_sum_equals_k(nums, k) << std::endl;
    std::cout << "Проверка полным перебором: "
              << subarray_sum_naive(nums, k) << std::endl;

    std::vector<int> nums2 = {3, 4, 7, 2, -3, 1, 4, 2};
    int k2 = 7;
    std::cout << "\nМассив: ";
    print_array(nums2);
    std::cout << ", k = " << k2 << std::endl;
    std::cout << "Количество подмассивов с суммой k (хеш-таблица): "
              << subarray_sum_equals_k(nums2, k2) << std::endl;
    std::cout << "Проверка полным перебором: "
              << subarray_sum_naive(nums2, k2) << std::endl;

    return 0;
}