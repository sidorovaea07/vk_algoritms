#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <iostream>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
#include <windows.h>
// Переключаем кодировку консоли на UTF-8, чтобы кириллица печаталась корректно
static void fix_console_encoding()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
static void fix_console_encoding() {}
#endif

// Печать массива в одну строку
static void print_array(const std::vector<int>& values)
{
    std::cout << "[";
    for (size_t i = 0; i < values.size(); ++i)
        std::cout << values[i] << (i + 1 < values.size() ? ", " : "");
    std::cout << "]";
}

// Построение массива префиксных сумм: prefix[i] = a[0] + ... + a[i-1]
// Размер на 1 больше исходного, prefix[0] = 0.
static std::vector<long long> build_prefix_sums(const std::vector<int>& a)
{
    std::vector<long long> prefix(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i)
        prefix[i + 1] = prefix[i] + a[i];
    return prefix;
}

// Печать массива префиксных сумм (для наглядности)
static void print_prefix_sums(const std::vector<long long>& prefix)
{
    std::cout << "[";
    for (size_t i = 0; i < prefix.size(); ++i)
        std::cout << prefix[i] << (i + 1 < prefix.size() ? ", " : "");
    std::cout << "]";
}

#endif
