#include "structures.h"

bool dfs_tree_check(const Graph& graph, int v, int parent,
                    std::vector<bool>& visited, bool& has_extra_edge)
{
    visited[v] = true;

    for (int neighbor : graph[v])
    {
        if (neighbor == parent)
            continue;

        if (visited[neighbor])
            has_extra_edge = true;
        else if (!dfs_tree_check(graph, neighbor, v, visited, has_extra_edge))
            return false;
    }

    return !has_extra_edge;
}

bool is_tree(const Graph& graph)
{
    if (graph.empty())
        return false;

    std::vector<bool> visited(graph.size(), false);
    bool has_extra_edge = false;

    // Обход из вершины 0: непосещённые после него вершины -> граф несвязный
    dfs_tree_check(graph, 0, -1, visited, has_extra_edge);

    if (has_extra_edge)
        return false;

    for (bool seen : visited)
        if (!seen)
            return false;

    return true;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 2: Является ли граф деревом" << std::endl;

    Graph tree = {
        {1, 2, 3},
        {0},
        {0},
        {0}
    };
    std::cout << "Граф-дерево:" << std::endl;
    print_graph(tree);
    std::cout << "Является деревом: " << (is_tree(tree) ? "да" : "нет") << std::endl;

    Graph cycle = {
        {1, 2},
        {0, 2},
        {0, 1}
    };
    std::cout << "\nГраф с циклом:" << std::endl;
    print_graph(cycle);
    std::cout << "Является деревом: " << (is_tree(cycle) ? "да" : "нет") << std::endl;

    Graph disconnected = {
        {1},
        {0},
        {}
    };
    std::cout << "\nНесвязный граф:" << std::endl;
    print_graph(disconnected);
    std::cout << "Является деревом: " << (is_tree(disconnected) ? "да" : "нет") << std::endl;

    return 0;
}

