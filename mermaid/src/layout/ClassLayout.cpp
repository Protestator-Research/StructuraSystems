/**
 * Layout of a class diagram: the sizes of the boxes from their texts, then the layered graph layout. Namespaces are
 * clusters, notes are nodes with an edge to their class.
 */

#include "DiagramLayoutSupport.h"
#include "TextBlocks.h"

#include <algorithm>
#include <cmath>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr double BoxPadding = 10;
        constexpr double MinimumBoxWidth = 90;
        constexpr double EmptyCompartment = 8;
        constexpr double CircleSize = 16;
        constexpr double NotePadding = 8;

        /** Sizes of one class before it is placed; the texts are relative to the box. */
        ClassBoxLayout measureClass(const ClassNode &node, int index, const ClassDiagram &diagram,
                                    const TextBlocks &blocks) {
            ClassBoxLayout box;
            box.Class = index;
            box.Style = styleFor(diagram.StyleDefinitions, node.StyleClasses, node.Styles);
            box.Interface = node.Interface;
            if (node.Interface) {
                box.Name = blocks.block(node.Label, TextRole::Emphasis);
                box.Bounds = {0, 0, CircleSize, CircleSize};
                return box;
            }
            std::string annotations;
            for (const std::string &annotation : node.Annotations) {
                annotations += (annotations.empty() ? "" : "\n") + std::string("\xC2\xAB") + annotation + "\xC2\xBB";
            }
            box.Annotations = blocks.block(annotations, TextRole::Participant);
            bool abstractClass = false;
            for (const std::string &annotation : node.Annotations) {
                abstractClass |= annotation == "abstract" || annotation == "Abstract";
            }
            box.Name = blocks.block(node.Label, abstractClass ? TextRole::Emphasis : TextRole::Heading);

            double width = std::max({MinimumBoxWidth - 2 * BoxPadding, box.Annotations.Bounds.Width,
                                     box.Name.Bounds.Width});
            const double lineHeight = blocks.size("Ag", TextRole::Message).Height;
            double y = 6;
            box.Annotations.Bounds.Y = y;
            y += box.Annotations.Bounds.Height;
            box.Name.Bounds.Y = y;
            y += box.Name.Bounds.Height + 6;
            box.FirstSeparator = y;
            const auto compartment = [&](const std::vector<ClassMember> &members) {
                double height = EmptyCompartment;
                for (const ClassMember &member : members) {
                    MemberLayout line;
                    line.Text = member.Text;
                    line.Abstract = member.Abstract;
                    line.Static = member.Static;
                    const TextRole role = member.Abstract ? TextRole::Emphasis : TextRole::Message;
                    const double textWidth = blocks.size(line.Text, role).Width;
                    line.Bounds = {BoxPadding, y + 4 + height - EmptyCompartment, textWidth, lineHeight};
                    width = std::max(width, textWidth);
                    box.Members.push_back(std::move(line));
                    height += lineHeight;
                }
                y += height;
            };
            compartment(node.Attributes);
            box.SecondSeparator = y;
            compartment(node.Methods);
            box.Bounds = {0, 0, std::ceil(width + 2 * BoxPadding), std::ceil(y)};
            return box;
        }

        class Builder {
        public:
            Builder(const ClassDiagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options)
                    : diagram(diagram), options(options), blocks(measurer, options.WrapWidth) {}

            ClassLayout build() {
                const auto classes = static_cast<int>(diagram.Classes.size());
                const auto namespaces = static_cast<int>(diagram.Namespaces.size());
                const bool horizontal = diagram.Flow == Direction::LeftToRight || diagram.Flow == Direction::RightToLeft;
                graph.Flow = diagram.Flow;
                for (int n = 0; n < namespaces; ++n) {
                    const ClassNamespace &space = diagram.Namespaces[static_cast<std::size_t>(n)];
                    titles.push_back(blocks.block(space.Label, TextRole::Fragment));
                    graph.Clusters.push_back({space.Parent >= 0 && space.Parent < namespaces ? space.Parent : -1,
                                              {titles.back().Bounds.Width + 8, titles.back().Bounds.Height + 4}});
                }
                for (int i = 0; i < classes; ++i) {
                    const ClassNode &node = diagram.Classes[static_cast<std::size_t>(i)];
                    boxes.push_back(measureClass(node, i, diagram, blocks));
                    GraphNode one;
                    one.Box = {boxes.back().Bounds.Width, boxes.back().Bounds.Height};
                    one.Cluster = node.Namespace;
                    if (node.Interface) {
                        // The name stands beside the circle: keep room for it.
                        const Size name{boxes.back().Name.Bounds.Width, boxes.back().Name.Bounds.Height};
                        one.CenterPorts = true;
                        one.After = horizontal ? name.Height + 4 : name.Width + 6;
                    }
                    graph.Nodes.push_back(one);
                }
                for (const ClassRelation &relation : diagram.Relations) {
                    if (relation.From < 0 || relation.To < 0 || relation.From >= classes || relation.To >= classes) {
                        continue;
                    }
                    RelationLayout line;
                    line.Line = relation.Line;
                    line.HeadAtFrom = relation.HeadAtFrom;
                    line.HeadAtTo = relation.HeadAtTo;
                    // An interface is the circle of the lollipop itself.
                    if (diagram.Classes[static_cast<std::size_t>(relation.From)].Interface
                        && line.HeadAtFrom == RelationEnd::Lollipop) {
                        line.HeadAtFrom = RelationEnd::None;
                    }
                    if (diagram.Classes[static_cast<std::size_t>(relation.To)].Interface
                        && line.HeadAtTo == RelationEnd::Lollipop) {
                        line.HeadAtTo = RelationEnd::None;
                    }
                    line.Label = blocks.block(relation.Label, TextRole::Message, true);
                    line.FromMultiplicity = blocks.block(relation.FromMultiplicity, TextRole::Message);
                    line.ToMultiplicity = blocks.block(relation.ToMultiplicity, TextRole::Message);
                    GraphEdge edge;
                    edge.From = relation.From;
                    edge.To = relation.To;
                    edge.Label = sizeOf(line.Label);
                    edge.FromLabel = sizeOf(line.FromMultiplicity);
                    edge.ToLabel = sizeOf(line.ToMultiplicity);
                    graph.Edges.push_back(edge);
                    lines.push_back(std::move(line));
                }
                const std::size_t relations = graph.Edges.size();
                std::vector<NoteLayout> notes;
                for (const ClassNote &note : diagram.Notes) {
                    NoteLayout placed;
                    placed.Text = blocks.block(note.Text, TextRole::Note, true);
                    GraphNode node;
                    node.Box = {placed.Text.Bounds.Width + 2 * NotePadding, placed.Text.Bounds.Height + 2 * NotePadding};
                    const bool attached = note.Class >= 0 && note.Class < classes;
                    node.Cluster = attached ? diagram.Classes[static_cast<std::size_t>(note.Class)].Namespace
                                            : note.Namespace;
                    const int index = static_cast<int>(graph.Nodes.size());
                    graph.Nodes.push_back(node);
                    if (attached) {
                        graph.Edges.push_back({index, note.Class});
                    }
                    notes.push_back(std::move(placed));
                }

                spreadEnds(horizontal);

                GraphOptions graphOptions;
                graphOptions.Margin = options.Margin;
                const GraphGeometry geometry = layoutGraph(graph, graphOptions);

                ClassLayout result;
                result.Title = blocks.block(diagram.Title, TextRole::Title);
                const TitlePlace place = placeTitle(result.Title, geometry.Width, geometry.Height, options.Margin);
                result.Width = place.Width;
                result.Height = place.Height;
                const double x = place.Left;
                const double y = place.Top;

                for (std::size_t n = 0; n < titles.size(); ++n) {
                    ContainerLayout container;
                    container.Bounds = geometry.Clusters[n];
                    if (container.Bounds.Width <= 0) continue;
                    shift(container.Bounds, x, y);
                    container.Title = titles[n];
                    Rect title = geometry.ClusterTitles[n];
                    shift(title, x, y);
                    centre(container.Title, title);
                    result.Namespaces.push_back(std::move(container));
                }
                // Outer namespaces first, so that the inner ones are painted over them.
                std::stable_sort(result.Namespaces.begin(), result.Namespaces.end(),
                                 [](const ContainerLayout &a, const ContainerLayout &b) {
                                     return a.Bounds.Width * a.Bounds.Height > b.Bounds.Width * b.Bounds.Height;
                                 });
                for (std::size_t i = 0; i < boxes.size(); ++i) {
                    ClassBoxLayout box = std::move(boxes[i]);
                    Rect node = geometry.Nodes[i];
                    shift(node, x, y);
                    placeBox(box, node, horizontal);
                    result.Classes.push_back(std::move(box));
                }
                for (std::size_t e = 0; e < relations; ++e) {
                    RelationLayout line = std::move(lines[e]);
                    const GraphRoute &route = geometry.Edges[e];
                    line.Points = route.Points;
                    shift(line.Points, x, y);
                    placeText(line.Label, route.Label, x, y);
                    placeText(line.FromMultiplicity, route.FromLabel, x, y);
                    placeText(line.ToMultiplicity, route.ToLabel, x, y);
                    result.Relations.push_back(std::move(line));
                }
                for (std::size_t i = 0; i < notes.size(); ++i) {
                    NoteLayout &note = notes[i];
                    note.Bounds = geometry.Nodes[static_cast<std::size_t>(classes) + i];
                    shift(note.Bounds, x, y);
                    centre(note.Text, note.Bounds);
                    result.Notes.push_back(std::move(note));
                }
                for (std::size_t e = relations; e < graph.Edges.size(); ++e) {
                    std::vector<Point> points = geometry.Edges[e].Points;
                    shift(points, x, y);
                    result.NoteLines.push_back(std::move(points));
                }
                return result;
            }

        private:
            /**
             * Makes the boxes with several relations large enough across the flow that the heads and multiplicities of
             * neighbouring relations stay apart.
             */
            void spreadEnds(bool horizontal) {
                constexpr int Most = 12;
                std::vector<int> degree(graph.Nodes.size(), 0);
                std::vector<bool> labelled(graph.Nodes.size(), false);
                for (const GraphEdge &edge : graph.Edges) {
                    if (edge.From == edge.To) continue;
                    for (const int node : {edge.From, edge.To}) {
                        ++degree[static_cast<std::size_t>(node)];
                        if (edge.FromLabel.Width > 0 || edge.ToLabel.Width > 0) {
                            labelled[static_cast<std::size_t>(node)] = true;
                        }
                    }
                }
                for (std::size_t i = 0; i < graph.Nodes.size(); ++i) {
                    GraphNode &node = graph.Nodes[i];
                    if (node.CenterPorts || degree[i] < 2) continue;
                    const double needed = (std::min(degree[i], Most) + 1) * (labelled[i] ? 24.0 : 17.0);
                    double &across = horizontal ? node.Box.Height : node.Box.Width;
                    across = std::max(across, needed);
                }
            }

            static Size sizeOf(const TextBlock &block) {
                if (block.Lines.empty()) return {};
                return {block.Bounds.Width + 6, block.Bounds.Height + 2};
            }

            static void placeText(TextBlock &block, Rect bounds, double x, double y) {
                if (block.Lines.empty()) return;
                shift(bounds, x, y);
                centre(block, bounds);
            }

            /** The box as the graph layout made it: possibly wider than measured. */
            void placeBox(ClassBoxLayout &box, const Rect &node, bool horizontal) const {
                if (box.Interface) {
                    box.Bounds = {node.centerX() - CircleSize / 2, node.centerY() - CircleSize / 2, CircleSize,
                                  CircleSize};
                    if (horizontal) {
                        TextBlocks::move(box.Name, node.centerX() - box.Name.Bounds.Width / 2, node.bottom() + 2);
                    } else {
                        TextBlocks::move(box.Name, node.right() + 4, node.centerY() - box.Name.Bounds.Height / 2);
                    }
                    return;
                }
                const double width = node.Width;
                box.Bounds = node;
                TextBlocks::move(box.Annotations, node.X + (width - box.Annotations.Bounds.Width) / 2,
                                 node.Y + box.Annotations.Bounds.Y);
                TextBlocks::move(box.Name, node.X + (width - box.Name.Bounds.Width) / 2, node.Y + box.Name.Bounds.Y);
                for (MemberLayout &member : box.Members) shift(member.Bounds, node.X, node.Y);
                box.FirstSeparator += node.Y;
                box.SecondSeparator += node.Y;
            }

            const ClassDiagram &diagram;
            const LayoutOptions &options;
            TextBlocks blocks;
            Graph graph;
            std::vector<TextBlock> titles;
            std::vector<ClassBoxLayout> boxes;
            std::vector<RelationLayout> lines;
        };
    }

    ClassLayout layoutClassDiagram(const ClassDiagram &diagram, const TextMeasurer &measurer,
                                   const LayoutOptions &options) {
        return Builder(diagram, measurer, options).build();
    }
}
