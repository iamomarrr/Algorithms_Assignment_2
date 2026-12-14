#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "Algorithms.h"

#include <cstddef>

const long long maxWeight = 9223372036854775807LL;

Graph sampleGraph() {
    return {{"A", "B", "C", "D"},
            {{0, 1, 2}, {1, 2, 2}, {0, 2, 3}, {2, 3, 1}, {0, 3, 9}, {1, 3, 7}}};
}

Graph disconnectedGraph() {
    return {{"A", "B", "C", "D"}, {{0, 1, 3}, {2, 3, 4}}};
}

Graph tiedGraph() {
    return {{"A", "B", "C", "D"}, {{0, 1, 1}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}}};
}

Graph detourGraph() {
    return {{"A", "B", "C"}, {{0, 2, 10}, {0, 1, 2}, {1, 2, 3}}};
}

Graph updatedDistancesGraph() {
    return {{"A", "B", "C", "D", "E"},
            {{0, 1, 9}, {0, 2, 2}, {2, 1, 2}, {1, 3, 10}, {0, 3, 20}, {2, 3, 30}}};
}

Graph largeDetourGraph() {
    return {{"A", "B", "C", "D"},
            {{0, 1, 10}, {0, 2, 12}, {1, 3, maxWeight}, {2, 3, 1}}};
}

std::size_t findInputEdge(const Graph& graph, int u, int v) {
    for (std::size_t i = 0; i < graph.edges.size(); ++i) {
        const Edge& edge = graph.edges[i];
        if ((edge.u == u && edge.v == v) || (edge.u == v && edge.v == u)) {
            return i;
        }
    }
    return graph.edges.size();
}

void checkTree(const Graph& graph, const MSTResult& tree) {
    REQUIRE(tree.exists);
    REQUIRE(tree.selectedEdges.size() == graph.names.size() - 1);

    std::vector<bool> usedEdge(graph.edges.size(), false);
    std::vector<std::size_t> component(graph.names.size());
    for (std::size_t i = 0; i < component.size(); ++i) {
        component[i] = i;
    }

    long long total = 0;
    for (const Edge& selected : tree.selectedEdges) {
        const std::size_t edge = findInputEdge(graph, selected.u, selected.v);
        REQUIRE(edge < graph.edges.size());
        REQUIRE(selected.weight == graph.edges[edge].weight);
        CHECK_FALSE(usedEdge[edge]);
        usedEdge[edge] = true;

        const std::size_t left = component[selected.u];
        const std::size_t right = component[selected.v];
        CHECK(left != right);
        for (std::size_t& label : component) {
            if (label == right) {
                label = left;
            }
        }

        REQUIRE(selected.weight <= maxWeight - total);
        total += selected.weight;
    }

    for (std::size_t label : component) {
        CHECK(label == component[0]);
    }
    CHECK(total == tree.totalWeight);
}

void checkPath(const Graph& graph, int source, int target, const PathResult& path) {
    REQUIRE(path.exists);
    REQUIRE_FALSE(path.vertices.empty());
    CHECK(path.vertices.front() == source);
    CHECK(path.vertices.back() == target);

    long long total = 0;
    std::vector<bool> seen(graph.names.size(), false);
    for (std::size_t i = 0; i < path.vertices.size(); ++i) {
        const int vertex = path.vertices[i];
        REQUIRE(vertex >= 0);
        const std::size_t index = vertex;
        REQUIRE(index < graph.names.size());
        CHECK_FALSE(seen[index]);
        seen[index] = true;

        if (i > 0) {
            const std::size_t edge = findInputEdge(graph, path.vertices[i - 1], vertex);
            REQUIRE(edge < graph.edges.size());
            REQUIRE(graph.edges[edge].weight <= maxWeight - total);
            total += graph.edges[edge].weight;
        }
    }
    CHECK(total == path.totalWeight);
}

void checkNoTree(const MSTResult& tree) {
    CHECK_FALSE(tree.exists);
    CHECK(tree.totalWeight == 0);
    CHECK(tree.selectedEdges.empty());
}

void checkNoPath(const PathResult& path) {
    CHECK_FALSE(path.exists);
    CHECK(path.totalWeight == 0);
    CHECK(path.vertices.empty());
}

void checkMinimumWeight(const Graph& graph, long long expectedWeight) {
    const MSTResult tree = minimumSpanningTree(graph);
    REQUIRE(tree.exists);
    CHECK(tree.totalWeight == expectedWeight);
}

long long exhaustivePath(const Graph& graph, int current, int target,
                         std::vector<bool>& onPath) {
    if (current == target) {
        return 0;
    }

    onPath[current] = true;
    long long best = -1;

    // Use the input edge list to try every simple route.
    for (const Edge& edge : graph.edges) {
        int next = -1;
        if (edge.u == current) {
            next = edge.v;
        } else if (edge.v == current) {
            next = edge.u;
        }
        if (next == -1 || onPath[next]) {
            continue;
        }

        const long long rest = exhaustivePath(graph, next, target, onPath);
        if (rest == -1 || rest > maxWeight - edge.weight) {
            continue;
        }

        const long long length = edge.weight + rest;
        if (best == -1 || length < best) {
            best = length;
        }
    }

    onPath[current] = false;
    return best;
}

void compareWithExhaustive(const Graph& graph, int source, int target) {
    REQUIRE(graph.names.size() <= 5);
    std::vector<bool> onPath(graph.names.size(), false);
    const long long expected = exhaustivePath(graph, source, target, onPath);
    const PathResult actual = shortestPath(graph, source, target);

    if (expected == -1) {
        checkNoPath(actual);
    } else {
        REQUIRE(actual.exists);
        CHECK(actual.totalWeight == expected);
    }
}

TEST_CASE("Sample uses original edges and gives a legal tree and route") {
    const Graph graph = sampleGraph();
    checkTree(graph, minimumSpanningTree(graph));
    checkPath(graph, 0, 3, shortestPath(graph, 0, 3));
}

TEST_CASE("One building has an empty tree and a one-building route") {
    const Graph graph{{"A"}, {}};
    checkTree(graph, minimumSpanningTree(graph));
    const PathResult route = shortestPath(graph, 0, 0);
    checkPath(graph, 0, 0, route);
    CHECK(route.vertices.size() == 1);
}

TEST_CASE("Buildings in different components have no route or campus tree") {
    const Graph graph = disconnectedGraph();
    checkNoTree(minimumSpanningTree(graph));
    checkNoPath(shortestPath(graph, 0, 2));
}

TEST_CASE("A disconnected campus can still have a route in one component") {
    const Graph graph = disconnectedGraph();
    checkNoTree(minimumSpanningTree(graph));
    const PathResult route = shortestPath(graph, 3, 2);
    checkPath(graph, 3, 2, route);
    CHECK(route.totalWeight == 4);
}

TEST_CASE("Tied trees and routes are checked by legality instead of a fixed order") {
    const Graph graph = tiedGraph();
    checkTree(graph, minimumSpanningTree(graph));
    checkPath(graph, 0, 3, shortestPath(graph, 0, 3));
}

TEST_CASE("The shortest route can use more segments than a direct link") {
    const Graph graph = detourGraph();
    const PathResult route = shortestPath(graph, 0, 2);
    checkPath(graph, 0, 2, route);
    CHECK(route.vertices.size() == 3);
    CHECK(route.totalWeight == 5);
}

TEST_CASE("A route from an isolated building to itself has zero length") {
    const Graph graph{{"A", "B", "C"}, {{0, 1, 8}}};
    const PathResult route = shortestPath(graph, 2, 2);
    checkPath(graph, 2, 2, route);
    CHECK(route.vertices.size() == 1);
    CHECK(route.totalWeight == 0);
}

TEST_CASE("Prim matches the known minimum weights on small graphs") {
    checkMinimumWeight(sampleGraph(), 5);
    checkMinimumWeight(tiedGraph(), 3);
    checkMinimumWeight(detourGraph(), 5);
    checkMinimumWeight({{"A"}, {}}, 0);
}

TEST_CASE("Exhaustive simple paths verify Dijkstra's optimality") {
    compareWithExhaustive(sampleGraph(), 0, 3);
    compareWithExhaustive({{"A"}, {}}, 0, 0);
    compareWithExhaustive(disconnectedGraph(), 0, 2);
    compareWithExhaustive(disconnectedGraph(), 3, 2);
    compareWithExhaustive(tiedGraph(), 0, 3);
    compareWithExhaustive(detourGraph(), 0, 2);
    compareWithExhaustive(updatedDistancesGraph(), 0, 3);
    compareWithExhaustive(updatedDistancesGraph(), 0, 4);
}

TEST_CASE("A path or tree can weigh the maximum 64-bit long long") {
    const Graph graph{{"A", "B"}, {{0, 1, maxWeight}}};
    const MSTResult tree = minimumSpanningTree(graph);
    checkTree(graph, tree);
    CHECK(tree.totalWeight == maxWeight);

    const PathResult route = shortestPath(graph, 0, 1);
    checkPath(graph, 0, 1, route);
    CHECK(route.totalWeight == maxWeight);
    compareWithExhaustive(graph, 0, 1);
}

TEST_CASE("A very long detour cannot wrap into a short route") {
    const Graph graph = largeDetourGraph();
    checkMinimumWeight(graph, 23);
    const PathResult route = shortestPath(graph, 0, 3);
    checkPath(graph, 0, 3, route);
    CHECK(route.totalWeight == 13);
    compareWithExhaustive(graph, 0, 3);
}

TEST_CASE("An incomplete tree is discarded before summing large weights") {
    const Graph graph{{"A", "B", "C", "D"}, {{0, 1, maxWeight}, {1, 2, 1}}};
    checkNoTree(minimumSpanningTree(graph));
    checkNoPath(shortestPath(graph, 0, 3));
}

TEST_CASE("Calling both functions preserves the original graph") {
    Graph graph = sampleGraph();
    const Graph saved = graph;
    minimumSpanningTree(graph);
    shortestPath(graph, 0, 3);

    CHECK(graph.names == saved.names);
    REQUIRE(graph.edges.size() == saved.edges.size());
    for (std::size_t i = 0; i < graph.edges.size(); ++i) {
        CHECK(graph.edges[i].u == saved.edges[i].u);
        CHECK(graph.edges[i].v == saved.edges[i].v);
        CHECK(graph.edges[i].weight == saved.edges[i].weight);
    }
}
