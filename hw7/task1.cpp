#include "structures.h"

bool dfs_cycle(const Graph& graph, int v, int parent, std::vector<int>& color)
{
    color[v] = 1;

    for (int neighbor : graph[v])
    {
        if (neighbor == parent)
            continue;

        if (color[neighbor] == 1)
            return true;

        if (color[neighbor] == 0 && dfs_cycle(graph, neighbor, v, color))
            return true;
    }

    color[v] = 2;
    return false;
}

bool has_cycle(const Graph& graph)
{
    std::vector<int> color(graph.size(), 0);

    // Граф может быть несвязным: запускаем DFS из каждой вершины
    for (int v = 0; v < static_cast<int>(graph.size()); ++v)
        if (color[v] == 0 && dfs_cycle(graph, v, -1, color))
            return true;

    return false;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 1: Поиск цикла в графе" << std::endl;

    Graph with_cycle = {
        {1, 2},
        {0, 2},
        {0, 1}
    };
    std::cout << "Граф с циклом:" << std::endl;
    print_graph(with_cycle);
    std::cout << "Содержит цикл: " << (has_cycle(with_cycle) ? "да" : "нет") << std::endl;

    Graph tree = {
        {1},
        {0, 2},
        {1, 3},
        {2}
    };
    std::cout << "\nДерево (без цикла):" << std::endl;
    print_graph(tree);
    std::cout << "Содержит цикл: " << (has_cycle(tree) ? "да" : "нет") << std::endl;

    return 0;
}
