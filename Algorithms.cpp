#include "Algorithms.h"

#include <cstddef>
#include <queue>

struct Neighbor {
    int vertex;
    std::size_t edgeIndex;
};

struct QueueEntry {
    long long key;
    int vertex;

    // Put the lower key at top of the queue.
    bool operator<(const QueueEntry& other) const {
        if (key != other.key) {
            return key > other.key;
        }

        return vertex > other.vertex;
    }
};

std::vector<std::vector<Neighbor>> buildAdjacency(const Graph& graph) {
    std::vector<std::vector<Neighbor>> neighbors(graph.names.size());

    for (std::size_t i = 0; i < graph.edges.size(); ++i) {
        const Edge& edge = graph.edges[i];
        neighbors[edge.u].push_back({edge.v, i});
        neighbors[edge.v].push_back({edge.u, i});
    }

    return neighbors;
}

MSTResult minimumSpanningTree(const Graph& graph) {
    const auto neighbors = buildAdjacency(graph);
    const std::size_t noEdge = graph.edges.size();
    std::vector<std::size_t> bestEdge(graph.names.size(), noEdge);
    std::vector<bool> inTree(graph.names.size(), false);
    std::priority_queue<QueueEntry> choices;
    choices.push({0, 0});

    MSTResult result{true, 0, {}};
    std::size_t included = 0;

    while (!choices.empty()) {
        const int vertex = choices.top().vertex;
        choices.pop();

        if (inTree[vertex]) {
            continue;
        }

        inTree[vertex] = true;
        ++included;
        if (vertex != 0) {
            result.selectedEdges.push_back(graph.edges[bestEdge[vertex]]);
        }
        if (included == graph.names.size()) {
            break;
        }

        for (const Neighbor& next : neighbors[vertex]) {
            const std::size_t oldEdge = bestEdge[next.vertex];
            const long long weight = graph.edges[next.edgeIndex].weight;
            if (!inTree[next.vertex] &&
                (oldEdge == noEdge || weight < graph.edges[oldEdge].weight)) {
                bestEdge[next.vertex] = next.edgeIndex;
                choices.push({weight, next.vertex});
            }
        }
    }

    if (included != graph.names.size()) {
        return {false, 0, {}};
    }

    for (const Edge& edge : result.selectedEdges) {
        result.totalWeight += edge.weight;
    }
    return result;
}

PathResult shortestPath(const Graph& graph, int source, int target) {
    if (source == target) {
        return {true, 0, {source}};
    }

    const auto neighbors = buildAdjacency(graph);
    const long long maxDistance = 9223372036854775807LL;
    // A distance of -1 means there is no known route yet
    std::vector<long long> distance(graph.names.size(), -1);
    std::vector<int> previous(graph.names.size(), -1);
    std::priority_queue<QueueEntry> choices;
    distance[source] = 0;
    choices.push({0, source});

    while (!choices.empty()) {
        const QueueEntry current = choices.top();
        choices.pop();

        if (current.key != distance[current.vertex]) {
            continue;
        }
        if (current.vertex == target) {
            break;
        }

        for (const Neighbor& next : neighbors[current.vertex]) {
            const long long weight = graph.edges[next.edgeIndex].weight;
            if (weight > maxDistance - current.key) {
                continue;
            }

            const long long candidate = current.key + weight;
            if (distance[next.vertex] == -1 || candidate < distance[next.vertex]) {
                distance[next.vertex] = candidate;
                previous[next.vertex] = current.vertex;
                choices.push({candidate, next.vertex});
            }
        }
    }

    if (distance[target] == -1) {
        return {false, 0, {}};
    }

    std::vector<int> backwards;
    for (int vertex = target; vertex != -1; vertex = previous[vertex]) {
        backwards.push_back(vertex);
    }

    PathResult result{true, distance[target], {}};
    for (std::size_t i = backwards.size(); i > 0; --i) {
        result.vertices.push_back(backwards[i - 1]);
    }
    return result;
}

