#include "structures.h"

const long long INF = std::numeric_limits<long long>::max();

std::vector<long long> dijkstra(const WeightedGraph& graph, int source)
{
    const int n = static_cast<int>(graph.size());
    std::vector<long long> dist(n, INF);
    dist[source] = 0;

    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> min_heap;
    min_heap.push({0, source});

    while (!min_heap.empty())
    {
        auto [current_dist, v] = min_heap.top();
        min_heap.pop();

        // Устаревшая запись: расстояние уже улучшено
        if (current_dist > dist[v])
            continue;

        for (const Edge& edge : graph[v])
        {
            long long candidate = current_dist + edge.weight;
            if (candidate < dist[edge.to])
            {
                dist[edge.to] = candidate;
                min_heap.push({candidate, edge.to});
            }
        }
    }

    return dist;
}

int main()
{
    fix_console_encoding();
    std::cout << "Задача 3: Алгоритм Дейкстры" << std::endl;

    WeightedGraph graph = {
        {{1, 4}, {2, 1}},
        {{0, 4}, {3, 1}},
        {{0, 1}, {3, 5}},
        {{1, 1}, {2, 5}}
    };

    int source = 0;
    std::cout << "Источник: " << source << std::endl;

    std::vector<long long> dist = dijkstra(graph, source);
    print_distances(dist);

    return 0;
}

