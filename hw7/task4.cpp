#include "structures.h"

bool is_bipartite(const Graph& graph)
{
    const int n = static_cast<int>(graph.size());
    std::vector<int> color(n, -1);  // -1 = не окрашена

    // Граф может быть несвязным: запускаем BFS из каждой неокрашенной вершины
    for (int start = 0; start < n; ++start)
    {
        if (color[start] != -1)
            continue;

        std::queue<int> q;
        color[start] = 0;
        q.push(start);

        while (!q.empty())
        {
            int v = q.front();
            q.pop();

            for (int neighbor : graph[v])
            {
                if (color[neighbor] == -1)
                {
                    color[neighbor] = 1 - color[v];
                    q.push(neighbor);
                }
                else if (color[neighbor] == color[v])
                {
                    return false;
                }
            }
        }
    }

    return true;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 4: Проверка на двудольность" << std::endl;

    Graph bipartite = {
        {1, 2},
        {0, 3},
        {0, 3},
        {1, 2}
    };
    std::cout << "Граф (чётный цикл):" << std::endl;
    print_graph(bipartite);
    std::cout << "Двудольный: " << (is_bipartite(bipartite) ? "да" : "нет") << std::endl;

    Graph not_bipartite = {
        {1, 2},
        {0, 2},
        {0, 1}
    };
    std::cout << "\nГраф (треугольник):" << std::endl;
    print_graph(not_bipartite);
    std::cout << "Двудольный: " << (is_bipartite(not_bipartite) ? "да" : "нет") << std::endl;

    return 0;
}
