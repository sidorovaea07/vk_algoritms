#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <windows.h>
// Переключаем кодировку консоли на UTF-8 для корректной кириллицы
static void fix_console_encoding()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
static void fix_console_encoding() {}
#endif

// Невзвешенный граф (список смежности) для задач 1, 2, 4
using Graph = std::vector<std::vector<int>>;

// Взвешенное ребро: (вершина, вес)
struct Edge
{
    int to;
    int weight;
};

// Взвешенный граф для алгоритма Дейкстры
using WeightedGraph = std::vector<std::vector<Edge>>;

static void print_graph(const Graph& graph)
{
    for (size_t v = 0; v < graph.size(); ++v)
    {
        std::cout << v << ": ";
        for (int neighbor : graph[v])
            std::cout << neighbor << " ";
        std::cout << std::endl;
    }
}

// Печать массива расстояний (INF печатаем как "inf")
static void print_distances(const std::vector<long long>& dist)
{
    const long long INF = std::numeric_limits<long long>::max();
    for (size_t v = 0; v < dist.size(); ++v)
    {
        std::cout << "до " << v << ": ";
        if (dist[v] == INF)
            std::cout << "inf";
        else
            std::cout << dist[v];
        std::cout << (v + 1 < dist.size() ? ", " : "");
    }
    std::cout << std::endl;
}

#endif