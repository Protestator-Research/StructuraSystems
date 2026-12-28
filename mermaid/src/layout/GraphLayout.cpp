/**
 * Layered graph layout.
 *
 * Every cluster is laid out on its own: its content is a graph of nodes and sub-clusters, a sub-cluster being one node
 * of it. An edge that leaves a cluster gets a "port" there, a helper node in a first or last layer of its own, so that
 * the part of the edge inside the cluster is routed like every other edge and the part outside starts at the border.
 *
 * One level is computed in "canonical" coordinates: the flow goes down, x is across. layoutGraph() swaps and mirrors
 * them for the other directions. The steps are the classic ones: cycle removal, layering (longest path), helper nodes
 * for long edges and labels, crossing reduction (barycentres), coordinates (repeated least squares with minimal
 * distances), routing. Nodes are centred in bands of equal height per layer; an edge is straight up and down inside a
 * band and only bends in the free gap between bands, so it cannot cross a node.
 */

#include "mermaid/GraphLayout.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <utility>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr double Huge = 1e7;
        constexpr double DummyWidth = 2;
        constexpr double DummyGap = 14;
        constexpr double Unset = std::numeric_limits<double>::quiet_NaN();

        double sane(double value) {
            return std::isfinite(value) && value > 0 ? std::min(value, Huge) : 0.0;
        }

        Size sane(Size size) { return {sane(size.Width), sane(size.Height)}; }

        std::size_t at(int index) { return static_cast<std::size_t>(index); }

        int count(std::size_t size) { return static_cast<int>(size); }

        /** A node of one level. All sizes are canonical: Width across, Height along the flow. */
        struct Item {
            double Width = 0;
            double Height = 0;
            double Before = 0;
            double After = 0;
            bool Center = false;
            int Port = 0;  ///< -1: on the low side of the level, +1: on the high side, 0: no port.
        };

        struct Edge {
            int From = 0;
            int To = 0;
            Size Label;  ///< Canonical.
            Size FromLabel;
            Size ToLabel;
            double FromOffset = Unset;  ///< Fixed place of the end, from the centre of the item.
            double ToOffset = Unset;
            int Length = 1;  ///< Least distance of the ranks, in steps.
        };

        struct Route {
            std::vector<Point> Points;
            Rect Label;
            Rect FromLabel;
            Rect ToLabel;
        };

        /** One level, laid out. */
        struct Placed {
            double Width = 0;
            double Height = 0;
            std::vector<Rect> Items;
            std::vector<Route> Routes;
        };

        struct Level {
            std::vector<Item> Items;
            std::vector<Edge> Edges;
        };

        /** Ranks of the items and which edges point against the flow. */
        struct Ranking {
            std::vector<int> Rank;
            std::vector<bool> Reversed;
            std::vector<int> Component;
            int Components = 0;
        };

        int find(std::vector<int> &parent, int i) {
            while (parent[at(i)] != i) {
                parent[at(i)] = parent[at(parent[at(i)])];
                i = parent[at(i)];
            }
            return i;
        }

        Ranking rank(const Level &level) {
            const int n = count(level.Items.size());
            const int m = count(level.Edges.size());
            Ranking result;
            result.Rank.assign(at(n), 0);
            result.Reversed.assign(at(m), false);
            result.Component.assign(at(n), -1);

            std::vector<int> root(at(n));
            std::iota(root.begin(), root.end(), 0);
            std::vector<std::vector<int>> out(at(n));
            bool labelled = false;
            for (int e = 0; e < m; ++e) {
                const Edge &edge = level.Edges[at(e)];
                labelled |= edge.Label.Width > 0;
                if (edge.From == edge.To) continue;
                out[at(edge.From)].push_back(e);
                root[at(find(root, edge.From))] = find(root, edge.To);
            }
            std::vector<int> number(at(n), -1);
            for (int i = 0; i < n; ++i) {
                const int r = find(root, i);
                if (number[at(r)] < 0) number[at(r)] = result.Components++;
                result.Component[at(i)] = number[at(r)];
            }

            // Depth first search without recursion; an edge back into the current path is turned around.
            std::vector<char> state(at(n), 0);
            std::vector<std::pair<int, std::size_t>> path;
            std::vector<int> finished;
            finished.reserve(at(n));
            for (int start = 0; start < n; ++start) {
                if (state[at(start)] != 0) continue;
                state[at(start)] = 1;
                path.emplace_back(start, 0);
                while (!path.empty()) {
                    const int node = path.back().first;
                    if (path.back().second >= out[at(node)].size()) {
                        state[at(node)] = 2;
                        finished.push_back(node);
                        path.pop_back();
                        continue;
                    }
                    const int e = out[at(node)][path.back().second++];
                    const int next = level.Edges[at(e)].To;
                    if (state[at(next)] == 1) {
                        result.Reversed[at(e)] = true;
                    } else if (state[at(next)] == 0) {
                        state[at(next)] = 1;
                        path.emplace_back(next, 0);
                    }
                }
            }

            // Longest path, in a topological order of the graph with the turned edges.
            std::vector<std::vector<std::pair<int, int>>> down(at(n));  // lower item and least distance
            std::vector<int> incoming(at(n), 0);
            const int step = labelled ? 2 : 1;
            for (int e = 0; e < m; ++e) {
                const Edge &edge = level.Edges[at(e)];
                if (edge.From == edge.To) continue;
                const int upper = result.Reversed[at(e)] ? edge.To : edge.From;
                const int lower = result.Reversed[at(e)] ? edge.From : edge.To;
                down[at(upper)].emplace_back(lower, step * std::clamp(edge.Length, 1, 16));
                ++incoming[at(lower)];
            }
            std::vector<int> order;
            order.reserve(at(n));
            std::vector<int> open = incoming;
            for (int i = 0; i < n; ++i) {
                if (open[at(i)] == 0) order.push_back(i);
            }
            for (std::size_t i = 0; i < order.size(); ++i) {
                for (const auto &[next, distance] : down[at(order[i])]) {
                    result.Rank[at(next)] = std::max(result.Rank[at(next)], result.Rank[at(order[i])] + distance);
                    if (--open[at(next)] == 0) order.push_back(next);
                }
            }
            // Sources move down to their successors, so that their edges are short.
            for (auto i = order.rbegin(); i != order.rend(); ++i) {
                if (incoming[at(*i)] != 0 || down[at(*i)].empty() || level.Items[at(*i)].Port != 0) continue;
                int lowest = std::numeric_limits<int>::max();
                for (const auto &[next, distance] : down[at(*i)]) lowest = std::min(lowest, result.Rank[at(next)] - distance);
                result.Rank[at(*i)] = std::max(0, lowest);
            }
            // Ports get layers of their own, before and after everything else.
            bool low = false;
            int last = 0;
            for (int i = 0; i < n; ++i) {
                low |= level.Items[at(i)].Port < 0;
                if (level.Items[at(i)].Port == 0) last = std::max(last, result.Rank[at(i)]);
            }
            for (int i = 0; i < n; ++i) {
                const int port = level.Items[at(i)].Port;
                if (port < 0) {
                    result.Rank[at(i)] = 0;
                } else if (port > 0) {
                    result.Rank[at(i)] = last + 1 + (low ? 1 : 0);
                } else if (low) {
                    ++result.Rank[at(i)];
                }
            }
            return result;
        }

        /** Positions with at least the given distances, as close as possible to the wishes (pool adjacent violators). */
        void separate(const std::vector<double> &wish, const std::vector<double> &weight,
                      const std::vector<double> &offset, std::vector<double> &result) {
            struct Pool {
                double Sum;
                double Weight;
                std::size_t Count;
            };
            std::vector<Pool> pools;
            pools.reserve(wish.size());
            for (std::size_t i = 0; i < wish.size(); ++i) {
                Pool pool{(wish[i] - offset[i]) * weight[i], weight[i], 1};
                while (!pools.empty() && pools.back().Sum / pools.back().Weight >= pool.Sum / pool.Weight) {
                    pool.Sum += pools.back().Sum;
                    pool.Weight += pools.back().Weight;
                    pool.Count += pools.back().Count;
                    pools.pop_back();
                }
                pools.push_back(pool);
            }
            result.resize(wish.size());
            std::size_t i = 0;
            for (const Pool &pool : pools) {
                const double value = pool.Sum / pool.Weight;
                for (std::size_t k = 0; k < pool.Count; ++k, ++i) result[i] = value + offset[i];
            }
        }

        /** One connected part of a level. */
        class ComponentLayout {
        public:
            ComponentLayout(const Level &level, const Ranking &ranking, const std::vector<int> &items,
                            const std::vector<int> &edges, const GraphOptions &options, int &dummies)
                    : level(level), ranking(ranking), options(options) {
                build(items, edges, dummies);
            }

            /** Writes into result, shifted by (0, 0); the size is returned. */
            Size run(Placed &result) {
                order();
                coordinates();
                bands();
                return route(result);
            }

        private:
            struct Vertex {
                double Width = 0;
                double Height = 0;
                double Before = 0;
                double After = 0;
                int Layer = 0;
                int Item = -1;  ///< -1 for helper nodes.
                bool Center = false;
                double X = 0;   ///< Centre.
                int Position = 0;
                std::vector<int> Up;  ///< Segments.
                std::vector<int> Down;
            };

            struct Segment {
                int Upper = 0;
                int Lower = 0;
                double UpperOffset = 0;
                double LowerOffset = 0;
                bool UpperFixed = false;
                bool LowerFixed = false;
            };

            struct Path {
                int Edge = 0;
                std::vector<int> Segments;  ///< From the upper end to the lower; empty for a channel.
                int LabelVertex = -1;
                int Upper = 0;  ///< Vertices of the ends.
                int Lower = 0;
                bool Reversed = false;
                double UpperOffset = 0;  ///< Channels only.
                double LowerOffset = 0;
            };

            const Level &level;
            const Ranking &ranking;
            const GraphOptions &options;
            std::vector<Vertex> vertices;
            std::vector<Segment> segments;
            std::vector<Path> paths;
            std::vector<int> loops;  ///< Edges from an item to itself.
            std::vector<std::vector<int>> layers;
            std::vector<double> bandTop;
            std::vector<double> bandHeight;
            std::vector<int> vertexOfItem;
            double stub = 0;

            void build(const std::vector<int> &items, const std::vector<int> &edges, int &dummies) {
                stub = options.Stub;
                vertexOfItem.assign(level.Items.size(), -1);
                int lowest = std::numeric_limits<int>::max();
                for (const int i : items) lowest = std::min(lowest, ranking.Rank[at(i)]);
                int highest = 0;
                for (const int i : items) {
                    const Item &item = level.Items[at(i)];
                    Vertex vertex;
                    vertex.Width = item.Width;
                    vertex.Height = item.Height;
                    vertex.Before = item.Before;
                    vertex.After = item.After;
                    vertex.Center = item.Center;
                    vertex.Item = i;
                    // Ports stay in the first and last layer of the whole level.
                    vertex.Layer = ranking.Rank[at(i)] - (item.Port < 0 ? 0 : lowest);
                    highest = std::max(highest, vertex.Layer);
                    vertexOfItem[at(i)] = count(vertices.size());
                    vertices.push_back(vertex);
                }
                // Room for loops and for the texts at the ends.
                std::vector<double> loopHeight(vertices.size(), 0);
                std::vector<double> loopWidth(vertices.size(), 0);
                std::vector<int> loopCount(vertices.size(), 0);
                std::vector<double> above(vertices.size(), 0);
                std::vector<double> below(vertices.size(), 0);
                std::vector<double> endWidth(vertices.size(), 0);
                for (const int e : edges) {
                    const Edge &edge = level.Edges[at(e)];
                    const int from = vertexOfItem[at(edge.From)];
                    const int to = vertexOfItem[at(edge.To)];
                    if (from == to) {
                        loops.push_back(e);
                        ++loopCount[at(from)];
                        loopHeight[at(from)] += edge.Label.Height + 4;
                        loopWidth[at(from)] = std::max(loopWidth[at(from)], edge.Label.Width + 8);
                        continue;
                    }
                    const bool reversed = ranking.Reversed[at(e)];
                    const int upper = reversed ? to : from;
                    const int lower = reversed ? from : to;
                    const Size upperLabel = reversed ? edge.ToLabel : edge.FromLabel;
                    const Size lowerLabel = reversed ? edge.FromLabel : edge.ToLabel;
                    if (upperLabel.Width > 0) below[at(upper)] += upperLabel.Width + 10;
                    if (lowerLabel.Width > 0) above[at(lower)] += lowerLabel.Width + 10;
                    endWidth[at(upper)] = std::max(endWidth[at(upper)], upperLabel.Width);
                    endWidth[at(lower)] = std::max(endWidth[at(lower)], lowerLabel.Width);
                    stub = std::max({stub, upperLabel.Height + 8, lowerLabel.Height + 8});
                }
                for (std::size_t v = 0; v < vertices.size(); ++v) {
                    Vertex &vertex = vertices[v];
                    vertex.Width = std::max(vertex.Width, std::min(std::max(above[v], below[v]) / 0.8, Huge));
                    if (endWidth[v] > 0) vertex.After += endWidth[v] + 8;
                    if (loopCount[v] > 0) {
                        vertex.After += loopCount[v] * options.LoopStep + loopWidth[v] + 6;
                        vertex.Height = std::max(vertex.Height, loopHeight[v]);
                        if (options.LoopPitch > 0) {
                            const double ends = 2 * (options.LoopSpread + (loopCount[v] - 1) * options.LoopPitch);
                            vertex.Height = std::max(vertex.Height, ends + 16);
                        }
                    }
                }
                layers.assign(at(highest) + 1, {});

                for (const int e : edges) {
                    const Edge &edge = level.Edges[at(e)];
                    if (edge.From == edge.To) continue;
                    Path path;
                    path.Edge = e;
                    path.Reversed = ranking.Reversed[at(e)];
                    path.Upper = vertexOfItem[at(path.Reversed ? edge.To : edge.From)];
                    path.Lower = vertexOfItem[at(path.Reversed ? edge.From : edge.To)];
                    const int span = vertices[at(path.Lower)].Layer - vertices[at(path.Upper)].Layer;
                    if (span - 1 > dummies) {
                        paths.push_back(std::move(path));
                        continue;
                    }
                    dummies -= std::max(0, span - 1);
                    int previous = path.Upper;
                    const int labelAt = edge.Label.Width > 0 && span > 1 ? span / 2 : -1;
                    for (int k = 1; k <= span; ++k) {
                        int next = path.Lower;
                        if (k < span) {
                            Vertex dummy;
                            dummy.Width = DummyWidth;
                            dummy.Layer = vertices[at(path.Upper)].Layer + k;
                            if (k == labelAt) {
                                dummy.Width = edge.Label.Width + 10;
                                dummy.Height = edge.Label.Height + 4;
                                path.LabelVertex = count(vertices.size());
                            }
                            next = count(vertices.size());
                            vertices.push_back(dummy);
                        }
                        Segment segment;
                        segment.Upper = previous;
                        segment.Lower = next;
                        const double upperFixed = path.Reversed ? edge.ToOffset : edge.FromOffset;
                        const double lowerFixed = path.Reversed ? edge.FromOffset : edge.ToOffset;
                        if (previous == path.Upper && !std::isnan(upperFixed)) {
                            segment.UpperOffset = upperFixed;
                            segment.UpperFixed = true;
                        }
                        if (next == path.Lower && !std::isnan(lowerFixed)) {
                            segment.LowerOffset = lowerFixed;
                            segment.LowerFixed = true;
                        }
                        const int s = count(segments.size());
                        segments.push_back(segment);
                        vertices[at(previous)].Down.push_back(s);
                        vertices[at(next)].Up.push_back(s);
                        path.Segments.push_back(s);
                        previous = next;
                    }
                    paths.push_back(std::move(path));
                }
            }

            /** Order inside the layers: by depth first search, then improved with barycentres. */
            void order() {
                std::vector<char> seen(vertices.size(), 0);
                std::vector<int> stack;
                std::vector<int> starts(vertices.size());
                std::iota(starts.begin(), starts.end(), 0);
                std::stable_sort(starts.begin(), starts.end(),
                                 [this](int a, int b) { return vertices[at(a)].Layer < vertices[at(b)].Layer; });
                for (const int start : starts) {
                    stack.push_back(start);
                    while (!stack.empty()) {
                        const int v = stack.back();
                        stack.pop_back();
                        if (seen[at(v)] != 0) continue;
                        seen[at(v)] = 1;
                        layers[at(vertices[at(v)].Layer)].push_back(v);
                        const auto &down = vertices[at(v)].Down;
                        for (auto s = down.rbegin(); s != down.rend(); ++s) stack.push_back(segments[at(*s)].Lower);
                    }
                }
                positions();
                if (layers.size() < 2) return;

                const std::size_t size = vertices.size() + segments.size();
                const int rounds = size < 500 ? 12 : size < 5000 ? 6 : size < 20000 ? 3 : 1;
                std::vector<std::vector<int>> best = layers;
                std::size_t fewest = crossings();
                for (int round = 0; round < rounds && fewest > 0; ++round) {
                    for (std::size_t l = 1; l < layers.size(); ++l) sortLayer(l, true);
                    for (std::size_t l = layers.size() - 1; l-- > 0;) sortLayer(l, false);
                    const std::size_t now = crossings();
                    if (now < fewest) {
                        fewest = now;
                        best = layers;
                    }
                }
                layers = std::move(best);
                positions();
            }

            void positions() {
                for (const auto &layer : layers) {
                    for (std::size_t i = 0; i < layer.size(); ++i) vertices[at(layer[i])].Position = static_cast<int>(i);
                }
            }

            /** Where a segment starts or ends, as a fraction of the place of its vertex. */
            double place(int vertex, bool fixed, double offset) const {
                const Vertex &v = vertices[at(vertex)];
                return v.Position + (fixed && v.Width > 0 ? offset / (v.Width + 1) : 0.0);
            }

            void sortLayer(std::size_t l, bool fromAbove) {
                auto &layer = layers[l];
                std::vector<std::pair<double, int>> keys;
                keys.reserve(layer.size());
                for (const int v : layer) {
                    const auto &list = fromAbove ? vertices[at(v)].Up : vertices[at(v)].Down;
                    double sum = 0;
                    for (const int s : list) {
                        const Segment &segment = segments[at(s)];
                        sum += fromAbove ? place(segment.Upper, segment.UpperFixed, segment.UpperOffset)
                                         : place(segment.Lower, segment.LowerFixed, segment.LowerOffset);
                    }
                    keys.emplace_back(list.empty() ? vertices[at(v)].Position : sum / static_cast<double>(list.size()), v);
                }
                std::stable_sort(keys.begin(), keys.end(),
                                 [](const auto &a, const auto &b) { return a.first < b.first; });
                for (std::size_t i = 0; i < layer.size(); ++i) {
                    layer[i] = keys[i].second;
                    vertices[at(layer[i])].Position = static_cast<int>(i);
                }
            }

            /** Number of crossings between all neighbouring layers. */
            std::size_t crossings() const {
                std::size_t total = 0;
                std::vector<std::size_t> tree;
                std::vector<int> ends;
                for (std::size_t l = 0; l + 1 < layers.size(); ++l) {
                    tree.assign(layers[l + 1].size() + 1, 0);
                    std::size_t inserted = 0;
                    for (const int v : layers[l]) {
                        ends.clear();
                        for (const int s : vertices[at(v)].Down) {
                            ends.push_back(vertices[at(segments[at(s)].Lower)].Position);
                        }
                        std::sort(ends.begin(), ends.end());
                        for (const int end : ends) {
                            std::size_t before = 0;
                            for (std::size_t i = at(end) + 1; i > 0; i -= i & (~i + 1)) before += tree[i];
                            total += inserted - before;
                            for (std::size_t i = at(end) + 1; i < tree.size(); i += i & (~i + 1)) ++tree[i];
                            ++inserted;
                        }
                    }
                }
                return total;
            }

            static double left(const Vertex &v) { return v.Width / 2 + v.Before; }
            static double rightSide(const Vertex &v) { return v.Width / 2 + v.After; }

            double gap(const Vertex &a, const Vertex &b) const {
                return a.Item < 0 || b.Item < 0 ? DummyGap : options.NodeGap;
            }

            /** Distributes the ends at one side of a vertex, in the order of their other ends. */
            void ports(int v, bool below) {
                const Vertex &vertex = vertices[at(v)];
                const auto &list = below ? vertex.Down : vertex.Up;
                std::vector<std::pair<double, int>> open;
                for (const int s : list) {
                    Segment &segment = segments[at(s)];
                    if (below ? segment.UpperFixed : segment.LowerFixed) continue;
                    const Vertex &other = vertices[at(below ? segment.Lower : segment.Upper)];
                    open.emplace_back(other.X, s);
                }
                std::stable_sort(open.begin(), open.end(),
                                 [](const auto &a, const auto &b) { return a.first < b.first; });
                const bool single = vertex.Center || vertex.Item < 0;
                for (std::size_t i = 0; i < open.size(); ++i) {
                    const double fraction = static_cast<double>(i + 1) / static_cast<double>(open.size() + 1);
                    const double offset = single ? 0 : (fraction - 0.5) * vertex.Width;
                    Segment &segment = segments[at(open[i].second)];
                    (below ? segment.UpperOffset : segment.LowerOffset) = offset;
                }
            }

            void coordinates() {
                for (const auto &layer : layers) {
                    double x = 0;
                    for (std::size_t i = 0; i < layer.size(); ++i) {
                        Vertex &v = vertices[at(layer[i])];
                        if (i > 0) x += gap(vertices[at(layer[i - 1])], v);
                        x += left(v);
                        v.X = x;
                        x += rightSide(v);
                    }
                    for (const int v : layer) vertices[at(v)].X -= x / 2;
                }
                const int rounds = vertices.size() < 5000 ? 8 : 3;
                for (int round = 0; round < rounds; ++round) {
                    for (int v = 0; v < count(vertices.size()); ++v) {
                        ports(v, true);
                        ports(v, false);
                    }
                    for (std::size_t l = 1; l < layers.size(); ++l) align(l, true, false);
                    for (std::size_t l = layers.size() - 1; l-- > 0;) align(l, false, true);
                }
                for (std::size_t l = 0; l < layers.size(); ++l) align(l, true, true);
                for (int v = 0; v < count(vertices.size()); ++v) {
                    ports(v, true);
                    ports(v, false);
                }
            }

            void align(std::size_t l, bool above, bool below) {
                const auto &layer = layers[l];
                std::vector<double> wish(layer.size());
                std::vector<double> weight(layer.size());
                std::vector<double> offset(layer.size());
                double total = 0;
                for (std::size_t i = 0; i < layer.size(); ++i) {
                    const Vertex &v = vertices[at(layer[i])];
                    if (i > 0) {
                        const Vertex &previous = vertices[at(layer[i - 1])];
                        total += rightSide(previous) + gap(previous, v) + left(v);
                    }
                    offset[i] = total;
                    double sum = 0;
                    double weights = 0;
                    const auto pull = [&](int s, bool fromAbove) {
                        const Segment &segment = segments[at(s)];
                        const Vertex &other = vertices[at(fromAbove ? segment.Upper : segment.Lower)];
                        const double there = other.X + (fromAbove ? segment.UpperOffset : segment.LowerOffset);
                        const double here = fromAbove ? segment.LowerOffset : segment.UpperOffset;
                        // Long edges are kept straight.
                        const double strength = v.Item < 0 && other.Item < 0 ? 8 : v.Item < 0 || other.Item < 0 ? 2 : 1;
                        sum += (there - here) * strength;
                        weights += strength;
                    };
                    if (above) {
                        for (const int s : v.Up) pull(s, true);
                    }
                    if (below) {
                        for (const int s : v.Down) pull(s, false);
                    }
                    wish[i] = weights > 0 ? sum / weights : v.X;
                    weight[i] = weights > 0 ? weights : 0.01;
                }
                std::vector<double> x;
                separate(wish, weight, offset, x);
                for (std::size_t i = 0; i < layer.size(); ++i) vertices[at(layer[i])].X = x[i];
            }

            void bands() {
                bool labelled = false;
                for (const Path &path : paths) labelled |= level.Edges[at(path.Edge)].Label.Width > 0;
                const double between = labelled ? options.LayerGap / 2 : options.LayerGap;
                bandTop.resize(layers.size());
                bandHeight.resize(layers.size());
                double y = 0;
                for (std::size_t l = 0; l < layers.size(); ++l) {
                    double height = 0;
                    bool real = false;
                    for (const int v : layers[l]) {
                        const Vertex &vertex = vertices[at(v)];
                        height = std::max(height, vertex.Height);
                        real |= vertex.Item >= 0 && level.Items[at(vertex.Item)].Port == 0;
                    }
                    if (real) height += 2 * stub;
                    if (l > 0) y += between;
                    bandTop[l] = y;
                    bandHeight[l] = height;
                    y += height;
                }
            }

            Rect rectOf(const Vertex &v) const {
                const auto l = at(v.Layer);
                return {v.X - v.Width / 2, bandTop[l] + (bandHeight[l] - v.Height) / 2, v.Width, v.Height};
            }

            Size route(Placed &result) {
                double lowestX = std::numeric_limits<double>::max();
                double highestX = std::numeric_limits<double>::lowest();
                for (const Vertex &v : vertices) {
                    lowestX = std::min(lowestX, v.X - left(v));
                    highestX = std::max(highestX, v.X + rightSide(v));
                }
                if (vertices.empty()) lowestX = highestX = 0;
                for (Vertex &v : vertices) v.X -= lowestX;
                double width = highestX - lowestX;
                const double height = bandTop.empty() ? 0 : bandTop.back() + bandHeight.back();

                for (const Vertex &v : vertices) {
                    if (v.Item >= 0) result.Items[at(v.Item)] = rectOf(v);
                }
                // Channel ends need places on their nodes.
                std::vector<int> upperCount(vertices.size(), 0);
                std::vector<int> upperSeen(vertices.size(), 0);
                std::vector<int> lowerCount(vertices.size(), 0);
                std::vector<int> lowerSeen(vertices.size(), 0);
                for (const Path &path : paths) {
                    if (!path.Segments.empty()) continue;
                    ++upperCount[at(path.Upper)];
                    ++lowerCount[at(path.Lower)];
                }
                for (Path &path : paths) {
                    const Edge &edge = level.Edges[at(path.Edge)];
                    Route &route = result.Routes[at(path.Edge)];
                    const Vertex &upper = vertices[at(path.Upper)];
                    const Vertex &lower = vertices[at(path.Lower)];
                    const Rect upperRect = rectOf(upper);
                    const Rect lowerRect = rectOf(lower);
                    double upperX = upper.X;
                    double lowerX = lower.X;
                    std::vector<Point> points;
                    if (!path.Segments.empty()) {
                        upperX += segments[at(path.Segments.front())].UpperOffset;
                        lowerX += segments[at(path.Segments.back())].LowerOffset;
                        points.push_back({upperX, upperRect.bottom()});
                        points.push_back({upperX, bandTop[at(upper.Layer)] + bandHeight[at(upper.Layer)]});
                        for (std::size_t i = 0; i + 1 < path.Segments.size(); ++i) {
                            const Vertex &dummy = vertices[at(segments[at(path.Segments[i])].Lower)];
                            points.push_back({dummy.X, bandTop[at(dummy.Layer)]});
                            points.push_back({dummy.X, bandTop[at(dummy.Layer)] + bandHeight[at(dummy.Layer)]});
                        }
                        points.push_back({lowerX, bandTop[at(lower.Layer)]});
                        points.push_back({lowerX, lowerRect.Y});
                        if (path.LabelVertex >= 0) {
                            const Vertex &dummy = vertices[at(path.LabelVertex)];
                            route.Label = {dummy.X - edge.Label.Width / 2,
                                           bandTop[at(dummy.Layer)] + (bandHeight[at(dummy.Layer)] - edge.Label.Height) / 2,
                                           edge.Label.Width, edge.Label.Height};
                        }
                    } else {
                        // Around the graph: along the free gaps and a column of its own.
                        const auto share = [](int index, int total) {
                            return static_cast<double>(index + 1) / static_cast<double>(total + 1) - 0.5;
                        };
                        if (!upper.Center) upperX += share(upperSeen[at(path.Upper)]++, upperCount[at(path.Upper)]) * upper.Width;
                        if (!lower.Center) lowerX += share(lowerSeen[at(path.Lower)]++, lowerCount[at(path.Lower)]) * lower.Width;
                        const double fixedUpper = path.Reversed ? edge.ToOffset : edge.FromOffset;
                        const double fixedLower = path.Reversed ? edge.FromOffset : edge.ToOffset;
                        if (!std::isnan(fixedUpper)) upperX = upper.X + fixedUpper;
                        if (!std::isnan(fixedLower)) lowerX = lower.X + fixedLower;
                        const double channel = width + 12;
                        const double from = bandTop[at(upper.Layer)] + bandHeight[at(upper.Layer)] + options.LayerGap / 4;
                        const double to = bandTop[at(lower.Layer)] - options.LayerGap / 4;
                        points = {{upperX, upperRect.bottom()}, {upperX, from}, {channel, from}, {channel, to},
                                  {lowerX, to}, {lowerX, lowerRect.Y}};
                        width = channel;
                        if (edge.Label.Width > 0) {
                            route.Label = {channel + 4, (from + to - edge.Label.Height) / 2, edge.Label.Width,
                                           edge.Label.Height};
                            width = route.Label.right();
                        }
                    }
                    const Size upperLabel = path.Reversed ? edge.ToLabel : edge.FromLabel;
                    const Size lowerLabel = path.Reversed ? edge.FromLabel : edge.ToLabel;
                    Rect upperBounds;
                    Rect lowerBounds;
                    if (upperLabel.Width > 0) {
                        upperBounds = {upperX + 7, upperRect.bottom() + 3, upperLabel.Width, upperLabel.Height};
                    }
                    if (lowerLabel.Width > 0) {
                        lowerBounds = {lowerX + 7, lowerRect.Y - 3 - lowerLabel.Height, lowerLabel.Width,
                                       lowerLabel.Height};
                    }
                    route.FromLabel = path.Reversed ? lowerBounds : upperBounds;
                    route.ToLabel = path.Reversed ? upperBounds : lowerBounds;
                    if (path.Reversed) std::reverse(points.begin(), points.end());
                    route.Points = std::move(points);
                }
                routeLoops(result);
                return {width, height};
            }

            void routeLoops(Placed &result) {
                std::vector<int> total(vertices.size(), 0);
                std::vector<int> seen(vertices.size(), 0);
                std::vector<double> y(vertices.size(), 0);
                std::vector<double> labels(vertices.size(), 0);
                for (const int e : loops) {
                    const auto v = at(vertexOfItem[at(level.Edges[at(e)].From)]);
                    ++total[v];
                    labels[v] += level.Edges[at(e)].Label.Height + 4;
                }
                for (const int e : loops) {
                    const Edge &edge = level.Edges[at(e)];
                    const auto v = at(vertexOfItem[at(edge.From)]);
                    const Rect rect = rectOf(vertices[v]);
                    const double step = (seen[v] + 1) * options.LoopStep;
                    const double part = static_cast<double>(seen[v] + 1) / static_cast<double>(total[v] + 1);
                    const double spread = std::min(rect.Height * 0.3, options.LoopSpread);
                    const double half = options.LoopPitch > 0 ? options.LoopSpread + seen[v] * options.LoopPitch
                                                              : spread * (0.4 + part);
                    const double from = rect.centerY() - half;
                    const double to = rect.centerY() + half;
                    Route &route = result.Routes[at(e)];
                    const double outer = rect.right() + step;
                    route.Points = {{rect.right(), from}, {outer, from}, {outer, to}, {rect.right(), to}};
                    if (edge.Label.Width > 0) {
                        route.Label = {rect.right() + total[v] * options.LoopStep + 4, rect.centerY() - labels[v] / 2 + y[v],
                                       edge.Label.Width, edge.Label.Height};
                        y[v] += edge.Label.Height + 4;
                    }
                    ++seen[v];
                }
            }
        };

        void shift(Route &route, double x, double y) {
            for (Point &p : route.Points) {
                p.X += x;
                p.Y += y;
            }
            for (Rect *r : {&route.Label, &route.FromLabel, &route.ToLabel}) {
                if (r->Width > 0 || r->Height > 0) {
                    r->X += x;
                    r->Y += y;
                }
            }
        }

        /** Lays out the connected parts and puts them side by side (in rows if they are very wide). */
        Placed place(const Level &level, const Ranking &ranking, const GraphOptions &options, int &dummies) {
            Placed result;
            result.Items.assign(level.Items.size(), Rect());
            result.Routes.assign(level.Edges.size(), Route());

            std::vector<std::vector<int>> items(at(ranking.Components));
            std::vector<std::vector<int>> edges(at(ranking.Components));
            bool ports = false;
            for (int i = 0; i < count(level.Items.size()); ++i) {
                items[at(ranking.Component[at(i)])].push_back(i);
                ports |= level.Items[at(i)].Port != 0;
            }
            for (int e = 0; e < count(level.Edges.size()); ++e) {
                edges[at(ranking.Component[at(level.Edges[at(e)].From)])].push_back(e);
            }
            double area = 0;
            for (const Item &item : level.Items) area += (item.Width + options.NodeGap) * (item.Height + 60);
            // Ports must stay at the first and last side, so only free parts are wrapped into rows.
            const double rowWidth = ports ? std::numeric_limits<double>::max()
                                          : std::max(2400.0, 2 * std::sqrt(area));
            double x = 0;
            double y = 0;
            double rowHeight = 0;
            for (int c = 0; c < ranking.Components; ++c) {
                Placed part;
                part.Items.assign(level.Items.size(), Rect());
                part.Routes.assign(level.Edges.size(), Route());
                ComponentLayout layout(level, ranking, items[at(c)], edges[at(c)], options, dummies);
                const Size size = layout.run(part);
                if (x > 0 && x + size.Width > rowWidth) {
                    x = 0;
                    y += rowHeight + options.ComponentGap;
                    rowHeight = 0;
                }
                for (const int i : items[at(c)]) {
                    Rect rect = part.Items[at(i)];
                    rect.X += x;
                    rect.Y += y;
                    result.Items[at(i)] = rect;
                }
                for (const int e : edges[at(c)]) {
                    shift(part.Routes[at(e)], x, y);
                    result.Routes[at(e)] = std::move(part.Routes[at(e)]);
                }
                result.Width = std::max(result.Width, x + size.Width);
                result.Height = std::max(result.Height, y + size.Height);
                x += size.Width + options.ComponentGap;
                rowHeight = std::max(rowHeight, size.Height);
            }
            return result;
        }

        /** The whole graph: clusters from the inside out. */
        class ClusterLayout {
        public:
            ClusterLayout(const Graph &graph, const GraphOptions &options)
                    : graph(graph), options(options), dummies(std::max(0, options.MaximumDummies)) {
                horizontal = graph.Flow == Direction::LeftToRight || graph.Flow == Direction::RightToLeft;
                prepare();
            }

            GraphGeometry run() {
                const Result root = level(-1, {});
                GraphGeometry geometry;
                geometry.Nodes.assign(graph.Nodes.size(), Rect());
                geometry.Clusters.assign(graph.Clusters.size(), Rect());
                geometry.ClusterTitles.assign(graph.Clusters.size(), Rect());
                geometry.Edges.assign(graph.Edges.size(), GraphRoute());
                const double margin = sane(options.Margin);
                const double along = root.Height + 2 * margin;
                const double across = root.Width + 2 * margin;
                geometry.Width = horizontal ? along : across;
                geometry.Height = horizontal ? across : along;
                const bool mirrored = graph.Flow == Direction::BottomToTop || graph.Flow == Direction::RightToLeft;
                const auto point = [&](Point p) {
                    p.X += margin;
                    p.Y += margin;
                    if (mirrored) p.Y = along - p.Y;
                    return horizontal ? Point{p.Y, p.X} : p;
                };
                const auto rectangle = [&](Rect r) {
                    if (r.Width <= 0 && r.Height <= 0) return Rect();
                    r.X += margin;
                    r.Y += margin;
                    if (mirrored) r.Y = along - r.Y - r.Height;
                    return horizontal ? Rect{r.Y, r.X, r.Height, r.Width} : r;
                };
                for (const auto &[node, rect] : root.Nodes) geometry.Nodes[at(node)] = rectangle(rect);
                for (const auto &[cluster, rect] : root.Clusters) geometry.Clusters[at(cluster)] = rectangle(rect);
                for (std::size_t c = 0; c < graph.Clusters.size(); ++c) {
                    const Rect &bounds = geometry.Clusters[c];
                    if (bounds.Width <= 0) continue;
                    const Size title = sane(graph.Clusters[c].Title);
                    geometry.ClusterTitles[c] = {bounds.centerX() - title.Width / 2, bounds.Y + 4, title.Width,
                                                 title.Height};
                }
                // Titles moved out of the way of edges.
                for (const auto &[cluster, rect] : root.Titles) geometry.ClusterTitles[at(cluster)] = rectangle(rect);
                for (const Piece &piece : root.Edges) {
                    GraphRoute &route = geometry.Edges[at(piece.Edge)];
                    for (const Point &p : piece.Line.Points) route.Points.push_back(point(p));
                    route.Label = rectangle(piece.Line.Label);
                    route.FromLabel = rectangle(piece.Line.FromLabel);
                    route.ToLabel = rectangle(piece.Line.ToLabel);
                }
                return geometry;
            }

        private:
            /** A port that an edge needs at a cluster: which edge, which of its ends is inside, which side. */
            struct PortRequest {
                int Edge = 0;
                bool FromEnd = true;  ///< The end of the edge inside the cluster is From.
                int Side = 1;         ///< -1: first side of the flow, +1: last side.
            };

            /** A route or a part of it, in canonical coordinates. */
            struct Piece {
                int Edge = 0;
                bool FromEnd = true;  ///< For parts: which end of the edge they start at.
                Route Line;
            };

            struct Result {
                double Width = 0;
                double Height = 0;
                std::vector<std::pair<int, Rect>> Nodes;
                std::vector<std::pair<int, Rect>> Clusters;
                std::vector<std::pair<int, Rect>> Titles;
                std::vector<Piece> Edges;    ///< Complete edges.
                std::vector<Piece> Ports;    ///< From an inner node to the border of this cluster, per request.
            };

            const Graph &graph;
            const GraphOptions &options;
            int dummies;
            bool horizontal = false;
            std::vector<int> parent;  ///< Effective parent of every cluster, -1 at the top, -2 if dissolved.
            std::vector<int> depth;
            std::vector<int> clusterOf;  ///< Effective cluster of every node.
            std::vector<std::vector<int>> childClusters;  ///< Index 0 is the top.
            std::vector<std::vector<int>> childNodes;
            std::vector<std::vector<int>> ownEdges;  ///< Edges whose nearest common cluster it is.

            void prepare() {
                const int clusters = count(graph.Clusters.size());
                parent.assign(at(clusters), -2);
                depth.assign(at(clusters), 0);
                std::vector<int> stand(at(clusters), -1);  // the cluster that replaces a dissolved one
                std::vector<char> state(at(clusters), 0);
                std::vector<int> chain;
                const int limit = std::max(1, std::min(options.MaximumClusterDepth, 200));
                for (int c = 0; c < clusters; ++c) {
                    chain.clear();
                    int current = c;
                    while (current >= 0 && current < clusters && state[at(current)] == 0) {
                        state[at(current)] = 1;
                        chain.push_back(current);
                        current = graph.Clusters[at(current)].Parent;
                    }
                    // A circle of parents ends at the top.
                    int above = -1;
                    if (current >= 0 && current < clusters && state[at(current)] == 2) above = stand[at(current)];
                    for (auto i = chain.rbegin(); i != chain.rend(); ++i) {
                        const int d = above < 0 ? 1 : depth[at(above)] + 1;
                        if (d <= limit) {
                            parent[at(*i)] = above;
                            depth[at(*i)] = d;
                            stand[at(*i)] = *i;
                            above = *i;
                        } else {
                            stand[at(*i)] = above;
                        }
                        state[at(*i)] = 2;
                    }
                }
                childClusters.assign(at(clusters) + 1, {});
                childNodes.assign(at(clusters) + 1, {});
                ownEdges.assign(at(clusters) + 1, {});
                for (int c = 0; c < clusters; ++c) {
                    if (parent[at(c)] >= -1) childClusters[at(parent[at(c)] + 1)].push_back(c);
                }
                for (int n = 0; n < count(graph.Nodes.size()); ++n) {
                    const int c = graph.Nodes[at(n)].Cluster;
                    clusterOf.push_back(c >= 0 && c < clusters ? stand[at(c)] : -1);
                    childNodes[at(clusterOf.back() + 1)].push_back(n);
                }
                for (int e = 0; e < count(graph.Edges.size()); ++e) {
                    const GraphEdge &edge = graph.Edges[at(e)];
                    if (edge.From < 0 || edge.To < 0 || edge.From >= count(graph.Nodes.size())
                        || edge.To >= count(graph.Nodes.size())) {
                        continue;
                    }
                    int a = clusterOf[at(edge.From)];
                    int b = clusterOf[at(edge.To)];
                    while (a != b) {
                        const int da = a < 0 ? 0 : depth[at(a)];
                        const int db = b < 0 ? 0 : depth[at(b)];
                        if (da >= db) a = parent[at(a)];
                        if (db > da || (da == db && a != b)) b = parent[at(b)];
                    }
                    ownEdges[at(a + 1)].push_back(e);
                }
            }

            /** The item of a level that holds the node: the node itself or the child cluster around it. */
            struct Holder {
                bool Cluster = false;
                int Index = -1;
            };

            Holder holder(int node, int cluster) const {
                int c = clusterOf[at(node)];
                if (c == cluster) return {false, node};
                while (c >= 0 && parent[at(c)] != cluster) c = parent[at(c)];
                return {true, c};
            }

            Result level(int cluster, const std::vector<PortRequest> &requests) {
                const auto slot = at(cluster + 1);
                Level data;
                std::vector<int> nodeItem;     // parallel to childNodes[slot]
                std::vector<int> clusterItem;  // parallel to childClusters[slot]
                std::vector<std::pair<int, int>> nodeIndex;
                std::vector<std::pair<int, int>> clusterIndex;
                for (const int n : childNodes[slot]) {
                    const GraphNode &node = graph.Nodes[at(n)];
                    Item item;
                    const Size box = sane(node.Box);
                    item.Width = horizontal ? box.Height : box.Width;
                    item.Height = horizontal ? box.Width : box.Height;
                    item.Before = sane(node.Before);
                    item.After = sane(node.After);
                    item.Center = node.CenterPorts;
                    nodeIndex.emplace_back(n, count(data.Items.size()));
                    data.Items.push_back(item);
                }
                for (const int c : childClusters[slot]) {
                    clusterIndex.emplace_back(c, count(data.Items.size()));
                    data.Items.emplace_back();
                }
                const auto itemOf = [&](const Holder &h) {
                    const auto &index = h.Cluster ? clusterIndex : nodeIndex;
                    const auto found = std::lower_bound(index.begin(), index.end(), std::make_pair(h.Index, 0));
                    return found->second;
                };
                const auto canonical = [this](Size s) {
                    s = sane(s);
                    return horizontal ? Size{s.Height, s.Width} : s;
                };

                // The edges of this level, then one edge per port request.
                struct Link {
                    int Edge = 0;
                    Holder From;
                    Holder To;
                };
                std::vector<Link> links;
                for (const int e : ownEdges[slot]) {
                    const GraphEdge &edge = graph.Edges[at(e)];
                    const Holder from = holder(edge.From, cluster);
                    const Holder to = holder(edge.To, cluster);
                    Edge one;
                    one.From = itemOf(from);
                    one.To = itemOf(to);
                    one.Label = canonical(edge.Label);
                    one.FromLabel = canonical(edge.FromLabel);
                    one.ToLabel = canonical(edge.ToLabel);
                    one.Length = edge.Length;
                    data.Edges.push_back(one);
                    links.push_back({e, from, to});
                }
                const int own = count(links.size());
                std::vector<int> portItem;
                for (const PortRequest &request : requests) {
                    const GraphEdge &edge = graph.Edges[at(request.Edge)];
                    const Holder inner = holder(request.FromEnd ? edge.From : edge.To, cluster);
                    Item port;
                    port.Port = request.Side;
                    portItem.push_back(count(data.Items.size()));
                    data.Items.push_back(port);
                    Edge one;
                    // Ranked from the low side to the high side.
                    one.From = request.Side < 0 ? portItem.back() : itemOf(inner);
                    one.To = request.Side < 0 ? itemOf(inner) : portItem.back();
                    const Size end = canonical(request.FromEnd ? edge.FromLabel : edge.ToLabel);
                    (request.Side < 0 ? one.ToLabel : one.FromLabel) = end;
                    data.Edges.push_back(one);
                    links.push_back({request.Edge, inner, inner});
                }

                // Layers first: they say at which side an edge leaves a child cluster.
                const Ranking ranking = rank(data);
                std::vector<std::vector<PortRequest>> wanted(childClusters[slot].size());
                std::vector<std::vector<std::pair<int, bool>>> used(childClusters[slot].size());
                const auto childNumber = [&](int c) {
                    const auto &list = childClusters[slot];
                    return static_cast<std::size_t>(std::lower_bound(list.begin(), list.end(), c) - list.begin());
                };
                const auto request = [&](int link, int child, bool fromEnd, int side) {
                    const std::size_t k = childNumber(child);
                    wanted[k].push_back({links[at(link)].Edge, fromEnd, side});
                    used[k].emplace_back(link, fromEnd);
                };
                for (int i = 0; i < count(links.size()); ++i) {
                    const Link &link = links[at(i)];
                    const Edge &edge = data.Edges[at(i)];
                    if (i < own) {
                        const bool downwards = ranking.Rank[at(edge.From)] < ranking.Rank[at(edge.To)];
                        if (link.From.Cluster) request(i, link.From.Index, true, downwards ? 1 : -1);
                        if (link.To.Cluster) request(i, link.To.Index, false, downwards ? -1 : 1);
                    } else if (link.From.Cluster) {
                        const PortRequest &outer = requests[at(i - own)];
                        request(i, link.From.Index, outer.FromEnd, outer.Side);
                    }
                }

                Result result;
                std::vector<Result> children;
                std::vector<std::vector<Piece>> fromPiece(links.size());  // parts inside child clusters
                for (std::size_t k = 0; k < childClusters[slot].size(); ++k) {
                    const int c = childClusters[slot][k];
                    children.push_back(levelOfCluster(c, wanted[k]));
                    Result &child = children.back();
                    Item &item = data.Items[at(clusterIndex[k].second)];
                    item.Width = child.Width;
                    item.Height = child.Height;
                    for (std::size_t p = 0; p < child.Ports.size(); ++p) {
                        const auto &[link, fromEnd] = used[k][p];
                        const Point end = child.Ports[p].Line.Points.empty() ? Point{child.Width / 2, 0}
                                                                              : child.Ports[p].Line.Points.back();
                        Edge &edge = data.Edges[at(link)];
                        const bool atFrom = link < own ? fromEnd
                                : requests[at(link - own)].Side > 0;  // the port edge starts at the inner item then
                        (atFrom ? edge.FromOffset : edge.ToOffset) = end.X - child.Width / 2;
                        fromPiece[at(link)].push_back(child.Ports[p]);
                    }
                }

                Placed placed = place(data, ranking, options, dummies);

                // Everything into the coordinates of this level.
                for (const auto &[n, i] : nodeIndex) result.Nodes.emplace_back(n, placed.Items[at(i)]);
                for (std::size_t k = 0; k < children.size(); ++k) {
                    const Rect bounds = placed.Items[at(clusterIndex[k].second)];
                    const Result &child = children[k];
                    result.Clusters.emplace_back(childClusters[slot][k], bounds);
                    const auto moved = [&](std::pair<int, Rect> entry) {
                        entry.second.X += bounds.X;
                        entry.second.Y += bounds.Y;
                        return entry;
                    };
                    for (const auto &entry : child.Nodes) result.Nodes.push_back(moved(entry));
                    for (const auto &entry : child.Clusters) result.Clusters.push_back(moved(entry));
                    for (const auto &entry : child.Titles) result.Titles.push_back(moved(entry));
                    for (Piece piece : child.Edges) {
                        shift(piece.Line,bounds.X, bounds.Y);
                        result.Edges.push_back(std::move(piece));
                    }
                }
                // Move the parts of the child clusters to where the clusters are.
                for (std::size_t k = 0; k < children.size(); ++k) {
                    const Rect bounds = placed.Items[at(clusterIndex[k].second)];
                    for (std::size_t p = 0; p < children[k].Ports.size(); ++p) {
                        const int link = used[k][p].first;
                        const bool fromEnd = used[k][p].second;
                        for (Piece &piece : fromPiece[at(link)]) {
                            if (piece.FromEnd == fromEnd) shift(piece.Line,bounds.X, bounds.Y);
                        }
                    }
                }

                for (int i = 0; i < count(links.size()); ++i) {
                    Route &route = placed.Routes[at(i)];
                    std::vector<Piece> &parts = fromPiece[at(i)];
                    const auto part = [&](bool fromEnd) -> const Piece * {
                        for (const Piece &p : parts) {
                            if (p.FromEnd == fromEnd) return &p;
                        }
                        return nullptr;
                    };
                    if (i < own) {
                        Piece whole;
                        whole.Edge = links[at(i)].Edge;
                        const Piece *head = part(true);
                        const Piece *tail = part(false);
                        std::vector<Point> points;
                        if (head != nullptr) points = head->Line.Points;
                        points.insert(points.end(), route.Points.begin(), route.Points.end());
                        if (tail != nullptr) points.insert(points.end(), tail->Line.Points.rbegin(), tail->Line.Points.rend());
                        whole.Line = std::move(route);
                        whole.Line.Points = std::move(points);
                        if (head != nullptr) whole.Line.FromLabel = head->Line.FromLabel;
                        if (tail != nullptr) whole.Line.ToLabel = tail->Line.FromLabel;
                        result.Edges.push_back(std::move(whole));
                    }
                }
                for (std::size_t r = 0; r < requests.size(); ++r) {
                    const int i = own + static_cast<int>(r);
                    Route route = std::move(placed.Routes[at(i)]);
                    // From the inner item to the port.
                    if (requests[r].Side < 0) {
                        std::reverse(route.Points.begin(), route.Points.end());
                        route.FromLabel = route.ToLabel;
                    }
                    route.ToLabel = Rect();
                    Piece piece;
                    piece.Edge = requests[r].Edge;
                    piece.FromEnd = requests[r].FromEnd;
                    const std::vector<Piece> &parts = fromPiece[at(i)];
                    if (!parts.empty()) {
                        piece.Line.Points = parts.front().Line.Points;
                        piece.Line.FromLabel = parts.front().Line.FromLabel;
                    } else {
                        piece.Line.FromLabel = route.FromLabel;
                    }
                    piece.Line.Points.insert(piece.Line.Points.end(), route.Points.begin(), route.Points.end());
                    result.Ports.push_back(std::move(piece));
                }
                result.Width = placed.Width;
                result.Height = placed.Height;
                return result;
            }

            /** A cluster: its content with padding and title, its ports led to the border. */
            Result levelOfCluster(int cluster, const std::vector<PortRequest> &requests) {
                Result result = level(cluster, requests);
                const double padding = sane(options.ClusterPadding);
                const Size title = sane(graph.Clusters[at(cluster)].Title);
                double lowX = padding;
                double lowY = padding;
                double width = result.Width + 2 * padding;
                double height = result.Height + 2 * padding;
                double titleY = 4;
                if (horizontal) {
                    // The title is beside the flow: across, at the low side.
                    lowX += title.Height;
                    width += title.Height;
                    const double extra = std::max(0.0, title.Width + 2 * padding - height);
                    lowY += extra / 2;
                    height += extra;
                } else {
                    height += title.Height;
                    if (graph.Flow == Direction::TopToBottom) lowY += title.Height;
                    const double extra = std::max(0.0, title.Width + 2 * padding - width);
                    lowX += extra / 2;
                    width += extra;
                }

                const auto move = [&](Rect &r) {
                    r.X += lowX;
                    r.Y += lowY;
                };
                for (auto &entry : result.Nodes) move(entry.second);
                for (auto &entry : result.Clusters) move(entry.second);
                for (auto &entry : result.Titles) move(entry.second);
                for (Piece &piece : result.Edges) shift(piece.Line,lowX, lowY);
                for (std::size_t p = 0; p < result.Ports.size(); ++p) {
                    Route &route = result.Ports[p].Line;
                    shift(route, lowX, lowY);
                    if (!route.Points.empty()) {
                        const double border = requests[p].Side < 0 ? 0 : height;
                        route.Points.push_back({route.Points.back().X, border});
                    }
                }

                if (!horizontal && title.Width > 0) {
                    // Put the title where no edge crosses it.
                    const int side = graph.Flow == Direction::TopToBottom ? -1 : 1;
                    std::vector<double> crossing;
                    for (std::size_t p = 0; p < result.Ports.size(); ++p) {
                        if (requests[p].Side == side && !result.Ports[p].Line.Points.empty()) {
                            crossing.push_back(result.Ports[p].Line.Points.back().X);
                        }
                    }
                    std::sort(crossing.begin(), crossing.end());
                    const double wanted = (width - title.Width) / 2;
                    double best = -1;
                    double low = 4;
                    for (std::size_t i = 0; i <= crossing.size(); ++i) {
                        const double high = i < crossing.size() ? crossing[i] - 4 : width - 4;
                        if (high - low >= title.Width) {
                            const double candidate = std::clamp(wanted, low, high - title.Width);
                            if (best < 0 || std::abs(candidate - wanted) < std::abs(best - wanted)) best = candidate;
                        }
                        if (i < crossing.size()) low = std::max(low, crossing[i] + 4);
                    }
                    if (best < 0) {
                        best = std::max(low, crossing.empty() ? 4 : crossing.back() + 4);
                        width = best + title.Width + 4;
                    }
                    titleY = graph.Flow == Direction::TopToBottom ? 4 : height - title.Height - 4;
                    result.Titles.emplace_back(cluster, Rect{best, titleY, title.Width, title.Height});
                }
                result.Width = width;
                result.Height = height;
                return result;
            }
        };
    }

    GraphGeometry layoutGraph(const Graph &graph, const GraphOptions &options) {
        return ClusterLayout(graph, options).run();
    }
}
