#include "Algorithms.h"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <map>

struct PrintedEdge {
    std::string first;
    std::string second;
    long long weight;

    bool operator<(const PrintedEdge& other) const {
        if (weight != other.weight) {
            return weight < other.weight;
        }
        if (first != other.first) {
            return first < other.first;
        }

        return second < other.second;
    }
};

void printMST(const Graph& graph, const MSTResult& tree) {
    std::cout << "MST\n";
    if (!tree.exists) {
        std::cout << "NONE\n";
        return;
    }

    std::vector<PrintedEdge> edges;
    for (const Edge& edge : tree.selectedEdges) {
        const std::string& first = graph.names[edge.u];
        const std::string& second = graph.names[edge.v];
        if (second < first) {
            edges.push_back({second, first, edge.weight});
        } else {
            edges.push_back({first, second, edge.weight});
        }
    }
    std::sort(edges.begin(), edges.end());

    std::cout << tree.totalWeight << ' ' << edges.size() << '\n';
    for (const PrintedEdge& edge : edges) {
        std::cout << edge.first << ' ' << edge.second << ' ' << edge.weight << '\n';
    }
}

void printPath(const Graph& graph, const PathResult& path) {
    std::cout << "DIJKSTRA\n";
    if (!path.exists) {
        std::cout << "NO_PATH\n";
        return;
    }

    std::cout << path.totalWeight << ' ' << path.vertices.size() - 1 << '\n';
    for (std::size_t i = 0; i < path.vertices.size(); ++i) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << graph.names[path.vertices[i]];
    }
    std::cout << '\n';
}

int main() {
    int buildingCount;
    std::size_t segmentCount;
    std::cin >> buildingCount >> segmentCount;

    Graph graph;
    std::map<std::string, int> ids;
    for (int i = 0; i < buildingCount; ++i) {
        std::string name;
        std::cin >> name;
        graph.names.push_back(name);
        ids[name] = i;
    }

    for (std::size_t i = 0; i < segmentCount; ++i) {
        std::string first;
        std::string second;
        long long weight;
        std::cin >> first >> second >> weight;
        graph.edges.push_back({ids[first], ids[second], weight});
    }

    std::string source;
    std::string target;
    std::cin >> source >> target;

    const MSTResult tree = minimumSpanningTree(graph);
    const PathResult path = shortestPath(graph, ids[source], ids[target]);
    printMST(graph, tree);
    printPath(graph, path);
}
