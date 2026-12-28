// The generic layered layout: invariants on random and hostile graphs.
#include "TestFramework.h"
#include "mermaid/GraphLayout.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <random>
#include <string>

using namespace StructuraSystems::Mermaid;

namespace {
    constexpr double Tolerance = 0.01;

    bool overlap(const Rect &a, const Rect &b) {
        return a.X < b.right() - Tolerance && b.X < a.right() - Tolerance && a.Y < b.bottom() - Tolerance
               && b.Y < a.bottom() - Tolerance;
    }

    bool inside(const Rect &inner, const Rect &outer) {
        return inner.X >= outer.X - Tolerance && inner.Y >= outer.Y - Tolerance
               && inner.right() <= outer.right() + Tolerance && inner.bottom() <= outer.bottom() + Tolerance;
    }

    bool present(const Rect &rect) { return rect.Width > 0 || rect.Height > 0; }

    /** Does the segment run through the inside of the rectangle (touching the border is fine)? */
    bool crosses(const Point &a, const Point &b, Rect r) {
        r = {r.X + 0.05, r.Y + 0.05, r.Width - 0.1, r.Height - 0.1};
        if (r.Width <= 0 || r.Height <= 0) return false;
        double t0 = 0;
        double t1 = 1;
        const double delta[2] = {b.X - a.X, b.Y - a.Y};
        const double start[2] = {a.X, a.Y};
        const double low[2] = {r.X, r.Y};
        const double high[2] = {r.right(), r.bottom()};
        for (int i = 0; i < 2; ++i) {
            if (std::abs(delta[i]) < 1e-12) {
                if (start[i] <= low[i] || start[i] >= high[i]) return false;
                continue;
            }
            double from = (low[i] - start[i]) / delta[i];
            double to = (high[i] - start[i]) / delta[i];
            if (from > to) std::swap(from, to);
            t0 = std::max(t0, from);
            t1 = std::min(t1, to);
            if (t0 >= t1) return false;
        }
        return true;
    }

    bool onBorder(const Point &p, const Rect &r) {
        const bool x = p.X >= r.X - Tolerance && p.X <= r.right() + Tolerance;
        const bool y = p.Y >= r.Y - Tolerance && p.Y <= r.bottom() + Tolerance;
        const bool edgeX = std::abs(p.X - r.X) <= Tolerance || std::abs(p.X - r.right()) <= Tolerance;
        const bool edgeY = std::abs(p.Y - r.Y) <= Tolerance || std::abs(p.Y - r.bottom()) <= Tolerance;
        return x && y && (edgeX || edgeY);
    }

    /** Is the cluster an ancestor of (or the cluster of) the node? */
    bool holds(const Graph &graph, int cluster, int node) {
        for (int c = graph.Nodes[static_cast<std::size_t>(node)].Cluster; c >= 0;
             c = graph.Clusters[static_cast<std::size_t>(c)].Parent) {
            if (c == cluster) return true;
        }
        return false;
    }

    bool isAncestor(const Graph &graph, int ancestor, int cluster) {
        for (int c = cluster; c >= 0; c = graph.Clusters[static_cast<std::size_t>(c)].Parent) {
            if (c == ancestor) return true;
        }
        return false;
    }

    struct Failures {
        int Count = 0;

        void add(const std::string &what, const std::string &context) {
            if (++Count <= 5) Testing::fail(__FILE__, __LINE__, what + " in " + context);
        }
    };

    void check(const Graph &graph, const GraphGeometry &geometry, const std::string &context, bool labelRules = true) {
        Failures failures;
        const Rect whole{0, 0, geometry.Width, geometry.Height};
        CHECK(std::isfinite(geometry.Width) && std::isfinite(geometry.Height));
        const auto finite = [&](const Rect &r) {
            return std::isfinite(r.X) && std::isfinite(r.Y) && std::isfinite(r.Width) && std::isfinite(r.Height);
        };
        for (std::size_t i = 0; i < graph.Nodes.size(); ++i) {
            const Rect &node = geometry.Nodes[i];
            if (!finite(node) || !inside(node, whole)) failures.add("node outside " + std::to_string(i), context);
            if (node.Width < graph.Nodes[i].Box.Width - Tolerance || node.Height < graph.Nodes[i].Box.Height - Tolerance) {
                failures.add("node too small " + std::to_string(i), context);
            }
        }
        if (graph.Nodes.size() <= 2000) {
            for (std::size_t i = 0; i < graph.Nodes.size(); ++i) {
                for (std::size_t j = i + 1; j < graph.Nodes.size(); ++j) {
                    if (overlap(geometry.Nodes[i], geometry.Nodes[j])) {
                        failures.add("nodes overlap " + std::to_string(i) + " " + std::to_string(j), context);
                    }
                }
            }
        }
        for (std::size_t c = 0; c < graph.Clusters.size(); ++c) {
            const Rect &cluster = geometry.Clusters[c];
            if (!present(cluster)) continue;
            const auto id = static_cast<int>(c);
            if (!inside(cluster, whole)) failures.add("cluster outside " + std::to_string(c), context);
            if (!inside(geometry.ClusterTitles[c], cluster)) failures.add("title outside " + std::to_string(c), context);
            for (std::size_t i = 0; i < graph.Nodes.size(); ++i) {
                const bool member = holds(graph, id, static_cast<int>(i));
                if (member && !inside(geometry.Nodes[i], cluster)) failures.add("node not in its cluster", context);
                if (!member && overlap(geometry.Nodes[i], cluster)) failures.add("node in a foreign cluster", context);
                if (present(geometry.ClusterTitles[c]) && overlap(geometry.Nodes[i], geometry.ClusterTitles[c])) {
                    failures.add("node on a title", context);
                }
            }
            for (std::size_t d = 0; d < graph.Clusters.size(); ++d) {
                if (d == c || !present(geometry.Clusters[d])) continue;
                const auto other = static_cast<int>(d);
                if (isAncestor(graph, id, other)) {
                    if (!inside(geometry.Clusters[d], cluster)) failures.add("cluster not nested", context);
                } else if (!isAncestor(graph, other, id) && overlap(cluster, geometry.Clusters[d])) {
                    failures.add("clusters overlap " + std::to_string(c) + " " + std::to_string(d), context);
                }
            }
            for (const GraphRoute &route : geometry.Edges) {
                for (std::size_t k = 0; k + 1 < route.Points.size(); ++k) {
                    if (crosses(route.Points[k], route.Points[k + 1], geometry.ClusterTitles[c])) {
                        failures.add("edge through a title", context);
                    }
                }
            }
        }
        for (std::size_t e = 0; e < graph.Edges.size(); ++e) {
            const GraphEdge &edge = graph.Edges[e];
            const GraphRoute &route = geometry.Edges[e];
            if (route.Points.size() < 2) {
                failures.add("edge without points " + std::to_string(e), context);
                continue;
            }
            const std::string name = "edge " + std::to_string(e) + " (" + std::to_string(edge.From) + ">"
                                     + std::to_string(edge.To) + ")";
            for (const Point &p : route.Points) {
                if (!std::isfinite(p.X) || !std::isfinite(p.Y) || p.X < -Tolerance || p.Y < -Tolerance
                    || p.X > geometry.Width + Tolerance || p.Y > geometry.Height + Tolerance) {
                    failures.add(name + " leaves the diagram", context);
                }
            }
            if (!onBorder(route.Points.front(), geometry.Nodes[static_cast<std::size_t>(edge.From)])) {
                failures.add(name + " does not start at its node", context);
            }
            if (!onBorder(route.Points.back(), geometry.Nodes[static_cast<std::size_t>(edge.To)])) {
                failures.add(name + " does not end at its node", context);
            }
            if (graph.Nodes.size() * graph.Edges.size() <= 2000000) {
                for (std::size_t i = 0; i < graph.Nodes.size(); ++i) {
                    for (std::size_t k = 0; k + 1 < route.Points.size(); ++k) {
                        if (crosses(route.Points[k], route.Points[k + 1], geometry.Nodes[i])) {
                            failures.add(name + " runs through node " + std::to_string(i), context);
                        }
                    }
                }
            }
            if (present(route.Label)) {
                if (!finite(route.Label) || !inside(route.Label, whole)) failures.add(name + " label outside", context);
                if (labelRules) {
                    for (std::size_t i = 0; i < graph.Nodes.size(); ++i) {
                        if (overlap(route.Label, geometry.Nodes[i])) failures.add(name + " label on a node", context);
                    }
                    for (std::size_t c = 0; c < graph.Clusters.size(); ++c) {
                        if (!present(geometry.Clusters[c])) continue;
                        const bool member = holds(graph, static_cast<int>(c), edge.From)
                                            && holds(graph, static_cast<int>(c), edge.To);
                        if (!member && overlap(route.Label, geometry.Clusters[c])) {
                            failures.add(name + " label on a foreign cluster", context);
                        }
                    }
                    for (std::size_t other = e + 1; other < graph.Edges.size(); ++other) {
                        if (present(geometry.Edges[other].Label) && overlap(route.Label, geometry.Edges[other].Label)) {
                            failures.add(name + " labels overlap", context);
                        }
                    }
                }
            } else if (edge.Label.Width > 0) {
                failures.add(name + " lost its label", context);
            }
            for (const Rect &end : {route.FromLabel, route.ToLabel}) {
                if (present(end) && !inside(end, whole)) failures.add(name + " end text outside", context);
            }
        }
    }

    Graph randomGraph(std::mt19937 &random, int nodes, int edges, int clusters) {
        Graph graph;
        const auto any = [&](int n) { return static_cast<int>(random() % static_cast<unsigned>(n)); };
        for (int c = 0; c < clusters; ++c) {
            graph.Clusters.push_back({c > 0 && any(2) == 0 ? any(c) : -1, {20.0 + any(120), 14}});
        }
        for (int n = 0; n < nodes; ++n) {
            GraphNode node;
            node.Box = {10.0 + any(100), 10.0 + any(70)};
            node.Cluster = clusters > 0 && any(3) != 0 ? any(clusters) : -1;
            node.CenterPorts = any(8) == 0;
            if (any(12) == 0) node.Before = any(60);
            if (any(12) == 0) node.After = any(60);
            graph.Nodes.push_back(node);
        }
        for (int e = 0; e < edges; ++e) {
            GraphEdge edge;
            edge.From = any(nodes);
            edge.To = any(10) == 0 ? edge.From : any(nodes);
            if (any(3) == 0) edge.Label = {10.0 + any(80), 14};
            if (any(6) == 0) edge.FromLabel = {8.0 + any(30), 14};
            if (any(6) == 0) edge.ToLabel = {8.0 + any(30), 14};
            graph.Edges.push_back(edge);
        }
        return graph;
    }

    constexpr Direction Directions[] = {Direction::TopToBottom, Direction::BottomToTop, Direction::LeftToRight,
                                        Direction::RightToLeft};

    double timed(const Graph &graph, GraphGeometry &geometry) {
        const auto start = std::chrono::steady_clock::now();
        geometry = layoutGraph(graph);
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    }

    void randomized(unsigned seed, int rounds, int maximumNodes, int maximumClusters) {
        std::mt19937 random(seed);
        for (int round = 0; round < rounds; ++round) {
            const int nodes = 1 + static_cast<int>(random() % static_cast<unsigned>(maximumNodes));
            const int edges = static_cast<int>(random() % static_cast<unsigned>(2 * nodes + 1));
            const int clusters = maximumClusters > 0 ? static_cast<int>(random() % static_cast<unsigned>(maximumClusters))
                                                     : 0;
            Graph graph = randomGraph(random, nodes, edges, clusters);
            for (const Direction direction : Directions) {
                graph.Flow = direction;
                check(graph, layoutGraph(graph), "round " + std::to_string(round) + " direction "
                                                 + std::to_string(static_cast<int>(direction)));
            }
            if (Testing::failures() > 0) return;
        }
    }
}

TEST(emptyAndSingle) {
    const GraphGeometry empty = layoutGraph(Graph());
    CHECK(empty.Nodes.empty() && empty.Edges.empty());
    Graph graph;
    graph.Nodes.push_back({{50, 20}});
    graph.Clusters.push_back({-1, {30, 14}});
    check(graph, layoutGraph(graph), "one node and an empty cluster");
}

TEST(chainGoesDownwards) {
    Graph graph;
    for (int i = 0; i < 4; ++i) graph.Nodes.push_back({{60, 30}});
    for (int i = 0; i < 3; ++i) graph.Edges.push_back({i, i + 1});
    const GraphGeometry geometry = layoutGraph(graph);
    check(graph, geometry, "chain");
    for (int i = 0; i < 3; ++i) CHECK(geometry.Nodes[i + 1].Y > geometry.Nodes[i].bottom());
    for (int i = 0; i < 3; ++i) CHECK(std::abs(geometry.Nodes[i + 1].centerX() - geometry.Nodes[i].centerX()) < 1);
    graph.Flow = Direction::LeftToRight;
    const GraphGeometry across = layoutGraph(graph);
    CHECK(across.Nodes[1].X > across.Nodes[0].right());
    graph.Flow = Direction::RightToLeft;
    CHECK(layoutGraph(graph).Nodes[1].right() < layoutGraph(graph).Nodes[0].X);
    graph.Flow = Direction::BottomToTop;
    CHECK(layoutGraph(graph).Nodes[1].bottom() < layoutGraph(graph).Nodes[0].Y);
}

TEST(deterministic) {
    std::mt19937 random(5);
    const Graph graph = randomGraph(random, 30, 45, 4);
    const GraphGeometry a = layoutGraph(graph);
    const GraphGeometry b = layoutGraph(graph);
    for (std::size_t i = 0; i < a.Nodes.size(); ++i) {
        CHECK(a.Nodes[i].X == b.Nodes[i].X && a.Nodes[i].Y == b.Nodes[i].Y);
    }
}

TEST(invalidReferencesAreIgnored) {
    Graph graph;
    graph.Nodes.push_back({{std::nan(""), -5}, 7});
    graph.Nodes.push_back({{1e300, 20}, 0});
    graph.Clusters.push_back({0, {10, 10}});  // its own parent
    graph.Edges.push_back({0, 9});
    graph.Edges.push_back({-1, 0});
    const GraphGeometry geometry = layoutGraph(graph);
    CHECK(std::isfinite(geometry.Width) && std::isfinite(geometry.Height));
    CHECK(geometry.Edges[0].Points.empty() && geometry.Edges[1].Points.empty());
}

TEST(randomSmall) { randomized(1, 300, 9, 0); }
TEST(randomMedium) { randomized(2, 40, 60, 0); }
TEST(randomClustersSmall) { randomized(3, 300, 10, 5); }
TEST(randomClustersMedium) { randomized(4, 40, 50, 12); }

TEST(typicalSizeIsFast) {
    std::mt19937 random(9);
    const Graph graph = randomGraph(random, 500, 800, 0);
    GraphGeometry geometry;
    const double seconds = timed(graph, geometry);
    std::cout << "500 nodes, 800 edges: " << seconds << " s" << std::endl;
    CHECK(seconds < 20);
    check(graph, geometry, "500 nodes", false);
}

TEST(longChain) {
    Graph graph;
    for (int i = 0; i < 10000; ++i) graph.Nodes.push_back({{40, 20}});
    for (int i = 0; i + 1 < 10000; ++i) graph.Edges.push_back({i, i + 1});
    graph.Edges.push_back({0, 9999});
    graph.Edges.push_back({9999, 0});
    GraphGeometry geometry;
    const double seconds = timed(graph, geometry);
    std::cout << "chain of 10000: " << seconds << " s" << std::endl;
    CHECK(seconds < 20);
    CHECK(geometry.Height > 10000 * 20);
    check(graph, geometry, "chain", false);
}

TEST(manyIsolatedNodesWrap) {
    Graph graph;
    for (int i = 0; i < 2000; ++i) graph.Nodes.push_back({{80, 30}});
    const GraphGeometry geometry = layoutGraph(graph);
    check(graph, geometry, "isolated");
    CHECK(geometry.Width < 20 * geometry.Height);
}

TEST(completeGraph) {
    Graph graph;
    for (int i = 0; i < 90; ++i) graph.Nodes.push_back({{40, 20}});
    for (int i = 0; i < 90; ++i) {
        for (int j = 0; j < 90; ++j) {
            if (i < j) graph.Edges.push_back({i, j});
        }
    }
    GraphGeometry geometry;
    const double seconds = timed(graph, geometry);
    std::cout << "complete graph of 90: " << seconds << " s" << std::endl;
    CHECK(seconds < 30);
    check(graph, geometry, "complete", false);
}

TEST(deepNesting) {
    Graph graph;
    for (int i = 0; i < 10000; ++i) graph.Clusters.push_back({i - 1, {20, 14}});
    graph.Nodes.push_back({{40, 20}, 9999});
    graph.Nodes.push_back({{40, 20}, 30});
    graph.Edges.push_back({0, 1});
    const GraphGeometry geometry = layoutGraph(graph);
    CHECK(std::isfinite(geometry.Width));
    CHECK(present(geometry.Clusters[0]) && !present(geometry.Clusters[9999]));
    CHECK(inside(geometry.Nodes[0], geometry.Clusters[63]));
}

int main(int argc, char **argv) { return Testing::runAll(argc > 1 ? argv[1] : nullptr); }
