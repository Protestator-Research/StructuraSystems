/**
 * Layout of a flowchart with the layered graph layout.
 *
 * A subgraph none of whose nodes is linked with the outside is laid out on its own, in its own direction, and is one
 * node of what surrounds it. A subgraph with such links is a cluster of the surrounding graph and follows its
 * direction, as in Mermaid. A link to such a cluster is routed to a node inside and cut at the border.
 */

#include "DiagramLayoutSupport.h"
#include "FlowShapes.h"
#include "TextBlocks.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr double InnerMargin = 14;  ///< Around the content of a subgraph that is laid out on its own.
        constexpr double TitleGap = 6;

        std::size_t at(int index) { return static_cast<std::size_t>(index); }

        /** A laid out part: a whole subgraph (or the diagram) in its own coordinates. */
        struct Fragment {
            double Width = 0;
            double Height = 0;
            std::vector<FlowContainerLayout> Containers;
            std::vector<FlowNodeLayout> Nodes;
            std::vector<std::pair<int, FlowLinkLayout>> Links;
        };

        void moveLines(std::vector<std::vector<Point>> &lines, double x, double y) {
            for (auto &line : lines) shift(line, x, y);
        }

        void append(Fragment &into, Fragment &&part, double x, double y) {
            for (FlowContainerLayout &container : part.Containers) {
                shift(container.Bounds, x, y);
                shift(container.Title, x, y);
                into.Containers.push_back(std::move(container));
            }
            for (FlowNodeLayout &node : part.Nodes) {
                shift(node.Bounds, x, y);
                shift(node.Label, x, y);
                shift(node.Outline, x, y);
                moveLines(node.Behind, x, y);
                moveLines(node.Decorations, x, y);
                moveLines(node.Solid, x, y);
                into.Nodes.push_back(std::move(node));
            }
            for (auto &[index, link] : part.Links) {
                shift(link.Points, x, y);
                shift(link.Label, x, y);
                into.Links.emplace_back(index, std::move(link));
            }
        }

        bool inside(const Rect &rect, const Point &point) {
            return point.X > rect.X + 0.01 && point.X < rect.right() - 0.01 && point.Y > rect.Y + 0.01
                   && point.Y < rect.bottom() - 0.01;
        }

        /** Cuts a line that runs into the rectangle at its border. */
        void cutAtEnd(std::vector<Point> &points, const Rect &rect) {
            for (std::size_t i = 1; i < points.size(); ++i) {
                if (!inside(rect, points[i])) continue;
                const Point a = points[i - 1];
                const Point b = points[i];
                if (inside(rect, a)) return;
                double t = 1;
                const auto crossing = [&](double from, double to, double border) {
                    if (std::abs(to - from) < 1e-9) return;
                    double s = (border - from) / (to - from);
                    // The point before may lie on the border, give or take rounding.
                    if (s < -1e-6 || s > 1 + 1e-6) return;
                    s = std::clamp(s, 0.0, 1.0);
                    const Point p{a.X + (b.X - a.X) * s, a.Y + (b.Y - a.Y) * s};
                    if (p.X >= rect.X - 0.01 && p.X <= rect.right() + 0.01 && p.Y >= rect.Y - 0.01
                        && p.Y <= rect.bottom() + 0.01) {
                        t = std::min(t, s);
                    }
                };
                crossing(a.X, b.X, rect.X);
                crossing(a.X, b.X, rect.right());
                crossing(a.Y, b.Y, rect.Y);
                crossing(a.Y, b.Y, rect.bottom());
                points.resize(i);
                points.push_back({a.X + (b.X - a.X) * t, a.Y + (b.Y - a.Y) * t});
                return;
            }
        }

        /** The point half way along the line. */
        Point middleOf(const std::vector<Point> &points) {
            double total = 0;
            for (std::size_t i = 1; i < points.size(); ++i) {
                total += std::hypot(points[i].X - points[i - 1].X, points[i].Y - points[i - 1].Y);
            }
            double rest = total / 2;
            for (std::size_t i = 1; i < points.size(); ++i) {
                const double length = std::hypot(points[i].X - points[i - 1].X, points[i].Y - points[i - 1].Y);
                if (length >= rest && length > 0) {
                    const double t = rest / length;
                    return {points[i - 1].X + (points[i].X - points[i - 1].X) * t,
                            points[i - 1].Y + (points[i].Y - points[i - 1].Y) * t};
                }
                rest -= length;
            }
            return points.empty() ? Point() : points.front();
        }

        bool onLine(const std::vector<Point> &points, const Rect &label) {
            for (std::size_t i = 1; i < points.size(); ++i) {
                const double left = std::min(points[i].X, points[i - 1].X);
                const double right = std::max(points[i].X, points[i - 1].X);
                const double top = std::min(points[i].Y, points[i - 1].Y);
                const double bottom = std::max(points[i].Y, points[i - 1].Y);
                if (right >= label.X && left <= label.right() && bottom >= label.Y && top <= label.bottom()) return true;
            }
            return false;
        }

        class Builder {
        public:
            Builder(const FlowDiagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options,
                    const FlowAdjustments &adjustments)
                    : diagram(diagram), options(options), adjustments(adjustments),
                      blocks(measurer, options.WrapWidth) {}

            FlowLayout build() {
                sortOut();
                Fragment whole = layoutScope(-1, diagram.Flow, options.Margin);

                FlowLayout result;
                result.Title = blocks.block(diagram.Title, TextRole::Title);
                const TitlePlace place = placeTitle(result.Title, whole.Width, whole.Height, options.Margin);
                result.Width = place.Width;
                result.Height = place.Height;
                Fragment moved;
                append(moved, std::move(whole), place.Left, place.Top);
                result.Subgraphs = std::move(moved.Containers);
                // Parents come before their subgraphs in the model.
                std::stable_sort(result.Subgraphs.begin(), result.Subgraphs.end(),
                                 [](const FlowContainerLayout &a, const FlowContainerLayout &b) {
                                     return a.Subgraph < b.Subgraph;
                                 });
                result.Nodes = std::move(moved.Nodes);
                std::stable_sort(result.Nodes.begin(), result.Nodes.end(),
                                 [](const FlowNodeLayout &a, const FlowNodeLayout &b) { return a.Node < b.Node; });
                result.Links.resize(diagram.Links.size());
                for (auto &[index, link] : moved.Links) result.Links[at(index)] = std::move(link);
                return result;
            }

        private:
            /** What belongs to one scope: the diagram or a subgraph. */
            struct Scope {
                std::vector<int> Nodes;
                std::vector<int> Subgraphs;
                std::vector<int> Links;  ///< Only of scopes that are laid out on their own.
            };

            Scope &scope(int subgraph) { return scopes[at(subgraph + 1)]; }

            int parentOf(int subgraph) const {
                const int parent = diagram.Subgraphs[at(subgraph)].Parent;
                return parent >= 0 && parent < subgraph ? parent : -1;
            }

            int subgraphOf(int node) const {
                const int subgraph = diagram.Nodes[at(node)].Subgraph;
                return subgraph >= 0 && subgraph < static_cast<int>(diagram.Subgraphs.size()) ? subgraph : -1;
            }

            /** The subgraph around the end of a link, -1 outside all. */
            int around(const FlowEnd &end) const { return end.Subgraph ? parentOf(end.Index) : subgraphOf(end.Index); }

            bool valid(const FlowEnd &end) const {
                const std::size_t size = end.Subgraph ? diagram.Subgraphs.size() : diagram.Nodes.size();
                return end.Index >= 0 && static_cast<std::size_t>(end.Index) < size;
            }

            /** Distributes nodes, subgraphs and links to the scopes and finds the subgraphs that are linked out. */
            void sortOut() {
                const int subgraphs = static_cast<int>(diagram.Subgraphs.size());
                scopes.resize(at(subgraphs) + 1);
                open.assign(at(subgraphs), false);
                depth.assign(at(subgraphs) + 1, 0);
                for (int s = 0; s < subgraphs; ++s) {
                    scope(parentOf(s)).Subgraphs.push_back(s);
                    depth[at(s + 1)] = depth[at(parentOf(s) + 1)] + 1;
                }
                for (int n = 0; n < static_cast<int>(diagram.Nodes.size()); ++n) scope(subgraphOf(n)).Nodes.push_back(n);
                // Every subgraph between an end and what both ends have in common is linked out.
                std::vector<int> common(diagram.Links.size(), -1);
                for (std::size_t l = 0; l < diagram.Links.size(); ++l) {
                    const FlowLink &link = diagram.Links[l];
                    if (!valid(link.From) || !valid(link.To)) continue;
                    int a = around(link.From);
                    int b = around(link.To);
                    while (a != b) {
                        if (depth[at(a + 1)] >= depth[at(b + 1)]) {
                            open[at(a)] = true;
                            a = parentOf(a);
                        } else {
                            open[at(b)] = true;
                            b = parentOf(b);
                        }
                    }
                    common[l] = a;
                }
                for (std::size_t l = 0; l < diagram.Links.size(); ++l) {
                    if (!valid(diagram.Links[l].From) || !valid(diagram.Links[l].To)) continue;
                    // Up to the next subgraph that is laid out on its own.
                    int owner = common[l];
                    while (owner >= 0 && open[at(owner)]) owner = parentOf(owner);
                    scope(owner).Links.push_back(static_cast<int>(l));
                }
            }

            bool within(int subgraph, int ancestor) const {
                while (subgraph >= 0 && subgraph != ancestor) subgraph = parentOf(subgraph);
                return subgraph == ancestor;
            }

            /** Is `inner` something inside the subgraph `outer`? */
            bool contains(const FlowEnd &outer, const FlowEnd &inner) const {
                if (!outer.Subgraph || outer == inner) return false;
                return within(inner.Subgraph ? inner.Index : subgraphOf(inner.Index), outer.Index);
            }

            FlowContainerLayout container(int subgraph) const {
                const FlowSubgraph &source = diagram.Subgraphs[at(subgraph)];
                FlowContainerLayout result;
                result.Subgraph = subgraph;
                result.Title = blocks.block(source.Title, TextRole::Fragment, true);
                // The default class is for nodes only.
                for (const std::string &name : source.StyleClasses) {
                    const auto found = diagram.StyleDefinitions.find(name);
                    if (found != diagram.StyleDefinitions.end()) applyStyle(result.Style, found->second);
                }
                for (const std::string &declarations : source.Styles) applyStyle(result.Style, declarations);
                return result;
            }

            /** The graph of one scope with everything in it that is not laid out on its own. */
            struct Content {
                Graph Layered;
                std::vector<FlowNodeLayout> Nodes;            ///< By graph node; Node -1 for boxes and helpers.
                std::vector<std::pair<int, Fragment>> Boxes;  ///< Graph node and its content.
                std::vector<FlowContainerLayout> BoxFrames;   ///< Parallel to Boxes.
                std::vector<FlowContainerLayout> Clusters;    ///< By graph cluster.
                std::vector<std::vector<int>> Members;        ///< Graph nodes in each cluster, also of inner ones.
                std::unordered_map<int, int> NodeIndex;       ///< Diagram node -> graph node.
                std::unordered_map<int, int> BoxIndex;        ///< Subgraph -> graph node.
                std::unordered_map<int, int> ClusterIndex;    ///< Subgraph -> graph cluster.
            };

            void addMember(Content &content, int cluster, int node) const {
                while (cluster >= 0) {
                    content.Members[at(cluster)].push_back(node);
                    cluster = content.Layered.Clusters[at(cluster)].Parent;
                }
            }

            int addNode(Content &content, int cluster, const GraphNode &node, FlowNodeLayout drawn) const {
                GraphNode placed = node;
                placed.Cluster = cluster;
                const int index = static_cast<int>(content.Layered.Nodes.size());
                content.Layered.Nodes.push_back(placed);
                content.Nodes.push_back(std::move(drawn));
                addMember(content, cluster, index);
                return index;
            }

            void fill(Content &content, int subgraph, int cluster, Direction flow, bool horizontal) {
                for (const int n : scope(subgraph).Nodes) {
                    const FlowNode &source = diagram.Nodes[at(n)];
                    FlowNodeLayout drawn;
                    drawn.Node = n;
                    drawn.Shape = source.Shape;
                    drawn.Style = styleFor(diagram.StyleDefinitions, source.StyleClasses, source.Styles);
                    if (FlowShapes::hasLabel(source.Shape)) {
                        drawn.Label = blocks.block(source.Label, TextRole::Message, true);
                    }
                    GraphNode node;
                    node.Box = adjustments.NodeSize
                               ? adjustments.NodeSize(n)
                               : FlowShapes::size(source.Shape, {drawn.Label.Bounds.Width, drawn.Label.Bounds.Height},
                                                  horizontal);
                    node.CenterPorts = FlowShapes::centerPorts(source.Shape);
                    content.NodeIndex[n] = addNode(content, cluster, node, std::move(drawn));
                }
                for (const int s : scope(subgraph).Subgraphs) {
                    FlowContainerLayout frame = container(s);
                    const Size title{frame.Title.Bounds.Width, frame.Title.Bounds.Height};
                    if (open[at(s)]) {
                        const int index = static_cast<int>(content.Layered.Clusters.size());
                        content.Layered.Clusters.push_back({cluster, {title.Width + 8, title.Height + TitleGap}});
                        content.Clusters.push_back(std::move(frame));
                        content.Members.emplace_back();
                        content.ClusterIndex[s] = index;
                        fill(content, s, index, flow, horizontal);
                        continue;
                    }
                    const Direction own = diagram.Subgraphs[at(s)].Flow.value_or(flow);
                    Fragment inner = layoutScope(s, own, InnerMargin);
                    GraphNode node;
                    const double header = frame.Title.Lines.empty() ? 0 : title.Height + TitleGap;
                    node.Box = {std::max({inner.Width, title.Width + 2 * InnerMargin, 60.0}),
                                std::max(inner.Height + header, 36.0)};
                    FlowNodeLayout none;
                    none.Node = -1;
                    const int index = addNode(content, cluster, node, std::move(none));
                    content.BoxIndex[s] = index;
                    content.Boxes.emplace_back(index, std::move(inner));
                    content.BoxFrames.push_back(std::move(frame));
                }
                // Something a link to an empty cluster can end at, and that gives the cluster a size.
                if (cluster >= 0 && content.Members[at(cluster)].empty()) {
                    FlowNodeLayout none;
                    none.Node = -1;
                    GraphNode node;
                    node.Box = {20, 10};
                    addNode(content, cluster, node, std::move(none));
                }
            }

            /** The graph node at the end of a link; for a cluster, the one of `preferred` that stands for it. */
            static int graphNodeOf(const Content &content, const FlowEnd &end, const std::vector<int> &preferred) {
                if (!end.Subgraph) {
                    const auto found = content.NodeIndex.find(end.Index);
                    return found == content.NodeIndex.end() ? -1 : found->second;
                }
                if (const auto box = content.BoxIndex.find(end.Index); box != content.BoxIndex.end()) return box->second;
                const auto cluster = content.ClusterIndex.find(end.Index);
                return cluster == content.ClusterIndex.end() ? -1 : preferred[at(cluster->second)];
            }

            Fragment layoutScope(int subgraph, Direction flow, double margin) {
                const bool horizontal = flow == Direction::LeftToRight || flow == Direction::RightToLeft;
                Content content;
                content.Layered.Flow = flow;
                fill(content, subgraph, -1, flow, horizontal);

                // A link into a cluster goes to a node without links from inside, a link out of it from one without.
                const std::size_t nodes = content.Layered.Nodes.size();
                std::vector<bool> entered(nodes, false);
                std::vector<bool> left(nodes, false);
                const std::vector<int> nobody(content.Members.size(), -1);
                for (const int l : scope(subgraph).Links) {
                    const FlowLink &link = diagram.Links[at(l)];
                    const int from = graphNodeOf(content, link.From, nobody);
                    const int to = graphNodeOf(content, link.To, nobody);
                    if (from >= 0 && to >= 0 && from != to) {
                        left[at(from)] = true;
                        entered[at(to)] = true;
                    }
                }
                std::vector<int> first(content.Members.size(), -1);
                std::vector<int> last(content.Members.size(), -1);
                for (std::size_t c = 0; c < content.Members.size(); ++c) {
                    const std::vector<int> &members = content.Members[c];
                    if (members.empty()) continue;
                    first[c] = members.front();
                    last[c] = members.back();
                    for (const int member : members) {
                        if (!entered[at(member)]) {
                            first[c] = member;
                            break;
                        }
                    }
                    for (auto member = members.rbegin(); member != members.rend(); ++member) {
                        if (!left[at(*member)]) {
                            last[c] = *member;
                            break;
                        }
                    }
                }

                std::vector<std::pair<int, FlowLinkLayout>> links;
                for (const int l : scope(subgraph).Links) {
                    const FlowLink &link = diagram.Links[at(l)];
                    FlowLinkLayout drawn;
                    drawn.Stroke = link.Stroke;
                    drawn.HeadAtFrom = link.HeadAtFrom;
                    drawn.HeadAtTo = link.HeadAtTo;
                    drawn.Label = blocks.block(link.Label, TextRole::Message, true);
                    for (const std::string &declarations : link.Styles) applyStyle(drawn.Style, declarations);
                    GraphEdge edge;
                    edge.From = graphNodeOf(content, link.From, last);
                    edge.To = graphNodeOf(content, link.To, first);
                    if (edge.From < 0 || edge.To < 0) continue;
                    if (!drawn.Label.Lines.empty()) {
                        edge.Label = {drawn.Label.Bounds.Width + 8, drawn.Label.Bounds.Height + 2};
                    }
                    edge.Length = link.Length;
                    edge.FromLabel = adjustments.LinkEnd;
                    edge.ToLabel = adjustments.LinkEnd;
                    content.Layered.Edges.push_back(edge);
                    links.emplace_back(l, std::move(drawn));
                }

                GraphOptions graphOptions = adjustments.Options;
                graphOptions.Margin = margin;
                const GraphGeometry geometry = layoutGraph(content.Layered, graphOptions);

                Fragment result;
                result.Width = geometry.Width;
                result.Height = geometry.Height;
                for (const auto &[c, index] : sorted(content.ClusterIndex)) {
                    FlowContainerLayout frame = std::move(content.Clusters[at(index)]);
                    frame.Bounds = geometry.Clusters[at(index)];
                    if (frame.Bounds.Width <= 0) continue;
                    centre(frame.Title, geometry.ClusterTitles[at(index)]);
                    result.Containers.push_back(std::move(frame));
                }
                for (std::size_t n = 0; n < nodes; ++n) {
                    FlowNodeLayout &node = content.Nodes[n];
                    node.Bounds = geometry.Nodes[n];
                    if (node.Node < 0) continue;
                    // The layout may have made the node wider; round shapes keep their form.
                    const Size wanted = content.Layered.Nodes[n].Box;
                    if (node.Bounds.Width > wanted.Width + 0.01 && FlowShapes::centerPorts(node.Shape)) {
                        node.Bounds = {node.Bounds.centerX() - wanted.Width / 2, node.Bounds.Y, wanted.Width,
                                       node.Bounds.Height};
                    }
                    FlowShapes::draw(node);
                }
                for (std::size_t b = 0; b < content.Boxes.size(); ++b) {
                    auto &[index, inner] = content.Boxes[b];
                    FlowContainerLayout frame = std::move(content.BoxFrames[b]);
                    frame.Bounds = geometry.Nodes[at(index)];
                    const double header = frame.Title.Lines.empty() ? 0 : frame.Title.Bounds.Height + TitleGap;
                    TextBlocks::move(frame.Title, frame.Bounds.centerX() - frame.Title.Bounds.Width / 2,
                                     frame.Bounds.Y + TitleGap / 2);
                    const double x = frame.Bounds.X + (frame.Bounds.Width - inner.Width) / 2;
                    const double y = frame.Bounds.Y + header + (frame.Bounds.Height - header - inner.Height) / 2;
                    result.Containers.push_back(std::move(frame));
                    append(result, std::move(inner), x, y);
                }
                for (std::size_t e = 0; e < links.size(); ++e) {
                    auto &[index, drawn] = links[e];
                    const FlowLink &link = diagram.Links[at(index)];
                    const GraphEdge &edge = content.Layered.Edges[e];
                    const GraphRoute &route = geometry.Edges[e];
                    drawn.Points = route.Points;
                    if (drawn.Points.size() >= 2) {
                        const auto finish = [&](const FlowEnd &end, int graphNode, const FlowEnd &other) {
                            const auto cluster = end.Subgraph ? content.ClusterIndex.find(end.Index)
                                                              : content.ClusterIndex.end();
                            // A link between a cluster and what is inside it ends at the nodes that stand for them.
                            if (cluster != content.ClusterIndex.end() && !contains(end, other)
                                && !contains(other, end)) {
                                cutAtEnd(drawn.Points, geometry.Clusters[at(cluster->second)]);
                            } else if (content.Nodes[at(graphNode)].Node >= 0) {
                                const std::size_t size = drawn.Points.size();
                                drawn.Points.back() = FlowShapes::attach(content.Nodes[at(graphNode)],
                                                                         drawn.Points[size - 2], drawn.Points.back());
                            }
                        };
                        finish(link.To, edge.To, link.From);
                        std::reverse(drawn.Points.begin(), drawn.Points.end());
                        finish(link.From, edge.From, link.To);
                        std::reverse(drawn.Points.begin(), drawn.Points.end());
                    }
                    if (!drawn.Label.Lines.empty()) {
                        centre(drawn.Label, route.Label);
                        const bool beside = adjustments.LoopLabelsBeside && edge.From == edge.To;
                        if (!beside && !onLine(drawn.Points, route.Label)) {
                            const Point middle = middleOf(drawn.Points);
                            TextBlocks::move(drawn.Label, middle.X - drawn.Label.Bounds.Width / 2,
                                             middle.Y - drawn.Label.Bounds.Height / 2);
                        }
                    }
                    if (link.Stroke == FlowStroke::Invisible) drawn.Points.clear();
                    result.Links.emplace_back(index, std::move(drawn));
                }
                for (std::size_t n = 0; n < nodes; ++n) {
                    if (content.Nodes[n].Node >= 0) result.Nodes.push_back(std::move(content.Nodes[n]));
                }
                return result;
            }

            /** The entries in the order of the subgraphs: results must not depend on the hashing. */
            static std::vector<std::pair<int, int>> sorted(const std::unordered_map<int, int> &map) {
                std::vector<std::pair<int, int>> entries(map.begin(), map.end());
                std::sort(entries.begin(), entries.end());
                return entries;
            }

            const FlowDiagram &diagram;
            const LayoutOptions &options;
            const FlowAdjustments &adjustments;
            TextBlocks blocks;
            std::vector<Scope> scopes;
            std::vector<bool> open;  ///< Per subgraph: a node in it is linked with the outside.
            std::vector<int> depth;  ///< Index subgraph + 1.
        };
    }

    FlowLayout layoutFlowchart(const FlowDiagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options) {
        return Builder(diagram, measurer, options, FlowAdjustments()).build();
    }

    FlowLayout layoutFlowGraph(const FlowDiagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options,
                               const FlowAdjustments &adjustments) {
        return Builder(diagram, measurer, options, adjustments).build();
    }
}
