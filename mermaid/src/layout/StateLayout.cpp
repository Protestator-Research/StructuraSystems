/**
 * Layout of a state diagram. Every composite state (and each of its concurrent regions) is a graph of its own, with its
 * own direction; the composite state is then one node of the graph around it. A transition between states in different
 * composite states therefore ends at the composite states.
 */

#include "DiagramLayoutSupport.h"
#include "TextBlocks.h"

#include "mermaid/Parser.h"

#include <algorithm>
#include <cmath>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr double StatePadding = 10;
        constexpr double MinimumStateWidth = 60;
        constexpr double MinimumStateHeight = 32;
        constexpr double StartSize = 14;
        constexpr double EndSize = 18;
        constexpr double ChoiceSize = 28;
        constexpr double BarLength = 70;
        constexpr double BarThickness = 8;
        constexpr double CompositePadding = 12;
        constexpr double NotePadding = 8;
        constexpr double NoteGap = 16;
        constexpr double RegionGap = 16;

        std::size_t at(int index) { return static_cast<std::size_t>(index); }

        /** The content of one scope, with positions relative to its top left corner. */
        struct Part {
            double Width = 0;
            double Height = 0;
            std::vector<StateBoxLayout> States;
            std::vector<TransitionLayout> Transitions;
            std::vector<StateNoteLayout> Notes;

            void append(Part &&other, double x, double y) {
                for (StateBoxLayout &box : other.States) {
                    shift(box.Bounds, x, y);
                    shift(box.Name, x, y);
                    shift(box.Description, x, y);
                    if (box.Separator > 0) box.Separator += y;
                    for (auto &[from, to] : box.Dividers) {
                        from = {from.X + x, from.Y + y};
                        to = {to.X + x, to.Y + y};
                    }
                    States.push_back(std::move(box));
                }
                for (TransitionLayout &line : other.Transitions) {
                    shift(line.Points, x, y);
                    shift(line.Label, x, y);
                    Transitions.push_back(std::move(line));
                }
                for (StateNoteLayout &note : other.Notes) {
                    shift(note.Bounds, x, y);
                    shift(note.Text, x, y);
                    shift(note.Line, x, y);
                    Notes.push_back(std::move(note));
                }
            }
        };

        class Builder {
        public:
            Builder(const StateDiagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options)
                    : diagram(diagram), options(options), blocks(measurer, options.WrapWidth) {}

            StateLayout build() {
                prepare();
                Part part = scope(-1, 0, diagram.Flow, 0);

                StateLayout result;
                result.Title = blocks.block(diagram.Title, TextRole::Title);
                const TitlePlace place = placeTitle(result.Title, part.Width, part.Height, options.Margin);
                result.Width = place.Width;
                result.Height = place.Height;
                Part whole;
                whole.append(std::move(part), place.Left, place.Top);
                result.States = std::move(whole.States);
                result.Transitions = std::move(whole.Transitions);
                result.Notes = std::move(whole.Notes);
                return result;
            }

        private:
            struct Link {
                int From = 0;  ///< States that are children of the scope.
                int To = 0;
                const Transition *Source = nullptr;
            };

            using Key = std::pair<int, int>;  ///< Composite state (-1 for the top) and region.

            const StateDiagram &diagram;
            const LayoutOptions &options;
            TextBlocks blocks;
            std::map<Key, std::vector<int>> children;
            std::map<Key, std::vector<Link>> links;
            std::vector<std::vector<const StateNoteText *>> notes;

            int count() const { return static_cast<int>(diagram.States.size()); }

            /** The parent, if it is a composite state that comes without a circle; else the top. */
            std::vector<int> parents;
            std::vector<int> regions;

            void prepare() {
                parents.assign(diagram.States.size(), -1);
                regions.assign(diagram.States.size(), 0);
                std::vector<int> depth(diagram.States.size(), 0);
                for (int i = 0; i < count(); ++i) {
                    const State &state = diagram.States[at(i)];
                    int parent = state.Parent;
                    // A broken model (a circle, too deep) is drawn flat.
                    int steps = 0;
                    for (int p = parent; p >= 0 && p < count(); p = diagram.States[at(p)].Parent) {
                        if (p == i || ++steps > MaximumBlockDepth + 1) {
                            parent = -1;
                            break;
                        }
                    }
                    if (parent >= count() || parent < 0 || diagram.States[at(parent)].Kind != StateKind::Composite) {
                        parent = -1;
                    }
                    parents[at(i)] = parent;
                    depth[at(i)] = parent < 0 ? 0 : steps;
                    regions[at(i)] = parent < 0 ? 0 : std::clamp(state.Region, 0, std::max(0, diagram.States[at(parent)].Regions - 1));
                    children[{parent, regions[at(i)]}].push_back(i);
                }
                notes.assign(diagram.States.size(), {});
                for (const StateNoteText &note : diagram.Notes) {
                    if (note.State >= 0 && note.State < count()) notes[at(note.State)].push_back(&note);
                }
                for (const Transition &transition : diagram.Transitions) {
                    if (transition.From < 0 || transition.To < 0 || transition.From >= count()
                        || transition.To >= count()) {
                        continue;
                    }
                    // Lift both ends to the children of the nearest common composite state.
                    int a = transition.From;
                    int b = transition.To;
                    const auto level = [&](int state) {
                        int result = 0;
                        for (int p = parents[at(state)]; p >= 0; p = parents[at(p)]) ++result;
                        return result;
                    };
                    int la = level(a);
                    int lb = level(b);
                    while (la > lb) {
                        a = parents[at(a)];
                        --la;
                    }
                    while (lb > la) {
                        b = parents[at(b)];
                        --lb;
                    }
                    while (parents[at(a)] != parents[at(b)]) {
                        a = parents[at(a)];
                        b = parents[at(b)];
                    }
                    // Between concurrent regions nothing can be drawn (the parser warns).
                    if (regions[at(a)] != regions[at(b)]) continue;
                    links[{parents[at(a)], regions[at(a)]}].push_back({a, b, &transition});
                }
            }

            static bool horizontal(Direction direction) {
                return direction == Direction::LeftToRight || direction == Direction::RightToLeft;
            }

            std::string nameOf(const State &state) const {
                return state.Descriptions.empty() ? state.Label : state.Descriptions.front();
            }

            static std::string rest(const State &state) {
                std::string text;
                for (std::size_t i = 1; i < state.Descriptions.size(); ++i) {
                    text += (text.empty() ? "" : "\n") + state.Descriptions[i];
                }
                return text;
            }

            /** One state as a box of its own; positions are relative to its top left corner. */
            Part measure(int index, Direction direction, int depth) {
                const State &state = diagram.States[at(index)];
                StateBoxLayout box;
                box.State = index;
                box.Kind = state.Kind;
                box.Style = styleFor(diagram.StyleDefinitions, state.StyleClasses, state.Styles);
                Part part;
                switch (state.Kind) {
                    case StateKind::Start:
                        box.Bounds = {0, 0, StartSize, StartSize};
                        break;
                    case StateKind::End:
                        box.Bounds = {0, 0, EndSize, EndSize};
                        break;
                    case StateKind::Choice:
                        box.Bounds = {0, 0, ChoiceSize, ChoiceSize};
                        break;
                    case StateKind::Fork:
                    case StateKind::Join:
                        box.Bounds = horizontal(direction) ? Rect{0, 0, BarThickness, BarLength}
                                                           : Rect{0, 0, BarLength, BarThickness};
                        break;
                    case StateKind::Simple: {
                        box.Name = blocks.block(nameOf(state), box.Style.Bold ? TextRole::Heading
                                                                             : TextRole::Participant, true);
                        box.Description = blocks.block(rest(state), TextRole::Message, true);
                        const double width = std::max({MinimumStateWidth, box.Name.Bounds.Width + 2 * StatePadding,
                                                       box.Description.Bounds.Width + 2 * StatePadding});
                        double height = std::max(MinimumStateHeight, box.Name.Bounds.Height + StatePadding);
                        if (!box.Description.Lines.empty()) {
                            box.Separator = height;
                            height += box.Description.Bounds.Height + StatePadding;
                        }
                        box.Bounds = {0, 0, std::ceil(width), std::ceil(height)};
                        TextBlocks::move(box.Name, (box.Bounds.Width - box.Name.Bounds.Width) / 2,
                                         box.Separator > 0 ? (box.Separator - box.Name.Bounds.Height) / 2
                                                           : (box.Bounds.Height - box.Name.Bounds.Height) / 2);
                        TextBlocks::move(box.Description, (box.Bounds.Width - box.Description.Bounds.Width) / 2,
                                         box.Separator + StatePadding / 2);
                        break;
                    }
                    case StateKind::Composite:
                        return composite(index, std::move(box), state.Flow.value_or(direction), depth);
                }
                part.Width = box.Bounds.Width;
                part.Height = box.Bounds.Height;
                part.States.push_back(std::move(box));
                return part;
            }

            Part composite(int index, StateBoxLayout box, Direction direction, int depth) {
                const State &state = diagram.States[at(index)];
                box.Name = blocks.block(nameOf(state), TextRole::Heading);
                box.Description = blocks.block(rest(state), TextRole::Message, true);
                const double titleHeight = box.Name.Bounds.Height + box.Description.Bounds.Height + StatePadding;
                const int regionCount = std::clamp(state.Regions, 1, MaximumBlockDepth + 1);
                std::vector<Part> content;
                for (int r = 0; r < regionCount; ++r) content.push_back(scope(index, r, direction, depth + 1));

                // Regions stand side by side across the flow.
                const bool beside = !horizontal(direction);
                double width = 0;
                double height = 0;
                for (const Part &part : content) {
                    if (beside) {
                        width += part.Width;
                        height = std::max(height, part.Height);
                    } else {
                        width = std::max(width, part.Width);
                        height += part.Height;
                    }
                }
                const double gaps = RegionGap * (regionCount - 1);
                (beside ? width : height) += gaps;
                const double titleWidth = std::max(box.Name.Bounds.Width, box.Description.Bounds.Width);
                const double inner = std::max({width, titleWidth, MinimumStateWidth});
                box.Bounds = {0, 0, std::ceil(inner + 2 * CompositePadding),
                              std::ceil(titleHeight + height + 2 * CompositePadding)};
                box.Separator = titleHeight;
                TextBlocks::move(box.Name, (box.Bounds.Width - box.Name.Bounds.Width) / 2, StatePadding / 2);
                TextBlocks::move(box.Description, (box.Bounds.Width - box.Description.Bounds.Width) / 2,
                                 StatePadding / 2 + box.Name.Bounds.Height);

                Part part;
                part.Width = box.Bounds.Width;
                part.Height = box.Bounds.Height;
                double x = CompositePadding + (inner - width) / 2;
                double y = titleHeight + CompositePadding;
                for (std::size_t r = 0; r < content.size(); ++r) {
                    Part &region = content[r];
                    if (r > 0) {
                        if (beside) {
                            box.Dividers.push_back({{x - RegionGap / 2, titleHeight},
                                                    {x - RegionGap / 2, box.Bounds.Height}});
                        } else {
                            box.Dividers.push_back({{0, y - RegionGap / 2}, {box.Bounds.Width, y - RegionGap / 2}});
                        }
                    }
                    const double regionX = beside ? x : CompositePadding + (inner - region.Width) / 2;
                    const double regionWidth = region.Width;
                    const double regionHeight = region.Height;
                    part.append(std::move(region), regionX, y);
                    if (beside) {
                        x += regionWidth + RegionGap;
                    } else {
                        y += regionHeight + RegionGap;
                    }
                }
                part.States.insert(part.States.begin(), std::move(box));
                return part;
            }

            /** The graph of the states of one composite state (or region), or of the top. */
            Part scope(int composite, int region, Direction direction, int depth) {
                Part result;
                const auto found = children.find({composite, region});
                if (found == children.end() || depth > MaximumBlockDepth + 1) return result;
                const std::vector<int> &members = found->second;
                const bool across = horizontal(direction);

                Graph graph;
                graph.Flow = direction;
                std::map<int, int> node;  // state -> node
                std::vector<Part> parts;
                std::vector<std::vector<StateNoteLayout>> left(members.size());
                std::vector<std::vector<StateNoteLayout>> rightSide(members.size());
                for (std::size_t i = 0; i < members.size(); ++i) {
                    const int state = members[i];
                    parts.push_back(measure(state, direction, depth));
                    node.emplace(state, static_cast<int>(i));
                    GraphNode one;
                    const State &source = diagram.States[at(state)];
                    one.Box = {parts.back().Width, parts.back().Height};
                    one.CenterPorts = source.Kind == StateKind::Start || source.Kind == StateKind::End
                                      || source.Kind == StateKind::Choice;
                    for (const StateNoteText *note : notes[at(state)]) {
                        StateNoteLayout placed;
                        placed.Text = blocks.block(note->Text, TextRole::Note, true);
                        placed.Bounds = {0, 0, placed.Text.Bounds.Width + 2 * NotePadding,
                                         placed.Text.Bounds.Height + 2 * NotePadding};
                        (note->Side == NoteSide::Left ? left[i] : rightSide[i]).push_back(std::move(placed));
                    }
                    // Notes stand beside the state, across the flow; the node is as large as they are along it.
                    for (const bool before : {true, false}) {
                        const auto &list = before ? left[i] : rightSide[i];
                        double most = 0;
                        double sum = 0;
                        for (const StateNoteLayout &note : list) {
                            most = std::max(most, across ? note.Bounds.Height : note.Bounds.Width);
                            sum += (across ? note.Bounds.Width : note.Bounds.Height) + 6;
                        }
                        if (list.empty()) continue;
                        (before ? one.Before : one.After) = most + NoteGap;
                        double &along = across ? one.Box.Width : one.Box.Height;
                        along = std::max(along, sum);
                    }
                    graph.Nodes.push_back(one);
                }
                const auto list = links.find({composite, region});
                std::vector<TransitionLayout> lines;
                if (list != links.end()) {
                    for (const Link &link : list->second) {
                        TransitionLayout line;
                        line.Label = blocks.block(link.Source->Label, TextRole::Message, true);
                        GraphEdge edge;
                        edge.From = node.at(link.From);
                        edge.To = node.at(link.To);
                        if (!line.Label.Lines.empty()) {
                            edge.Label = {line.Label.Bounds.Width + 6, line.Label.Bounds.Height + 2};
                        }
                        graph.Edges.push_back(edge);
                        lines.push_back(std::move(line));
                    }
                }

                GraphOptions graphOptions;
                graphOptions.Margin = composite < 0 ? options.Margin : 2;
                const GraphGeometry geometry = layoutGraph(graph, graphOptions);
                result.Width = geometry.Width;
                result.Height = geometry.Height;

                // Where the loops of a node end, so that notes stand beyond them.
                std::vector<double> loopEnd(members.size(), 0);
                for (std::size_t e = 0; e < graph.Edges.size(); ++e) {
                    if (graph.Edges[e].From != graph.Edges[e].To) continue;
                    const std::size_t n = at(graph.Edges[e].From);
                    const Rect &rect = geometry.Nodes[n];
                    for (const Point &point : geometry.Edges[e].Points) {
                        loopEnd[n] = std::max(loopEnd[n], across ? point.Y - rect.bottom() : point.X - rect.right());
                    }
                    const Rect &label = geometry.Edges[e].Label;
                    loopEnd[n] = std::max(loopEnd[n], across ? label.bottom() - rect.bottom() : label.right() - rect.right());
                }

                std::vector<Rect> shapes(members.size());
                for (std::size_t i = 0; i < members.size(); ++i) {
                    const Rect &rect = geometry.Nodes[i];
                    Part &part = parts[i];
                    double x = rect.centerX() - part.Width / 2;
                    double y = rect.centerY() - part.Height / 2;
                    shapes[i] = {x, y, part.Width, part.Height};
                    const Rect shape = shapes[i];
                    result.append(std::move(part), x, y);
                    for (const bool before : {true, false}) {
                        auto &beside = before ? left[i] : rightSide[i];
                        if (beside.empty()) continue;
                        double sum = -6;
                        for (const StateNoteLayout &note : beside) sum += (across ? note.Bounds.Width : note.Bounds.Height) + 6;
                        double cursor = (across ? rect.centerX() : rect.centerY()) - sum / 2;
                        for (StateNoteLayout &note : beside) {
                            if (across) {
                                note.Bounds.X = cursor;
                                note.Bounds.Y = before ? rect.Y - NoteGap - note.Bounds.Height
                                                       : rect.bottom() + loopEnd[i] + NoteGap;
                                cursor += note.Bounds.Width + 6;
                                note.Line = {{note.Bounds.centerX(), before ? note.Bounds.bottom() : note.Bounds.Y},
                                             {std::clamp(note.Bounds.centerX(), shape.X, shape.right()),
                                              before ? shape.Y : shape.bottom()}};
                            } else {
                                note.Bounds.Y = cursor;
                                note.Bounds.X = before ? rect.X - NoteGap - note.Bounds.Width
                                                       : rect.right() + loopEnd[i] + NoteGap;
                                cursor += note.Bounds.Height + 6;
                                note.Line = {{before ? note.Bounds.right() : note.Bounds.X, note.Bounds.centerY()},
                                             {before ? shape.X : shape.right(),
                                              std::clamp(note.Bounds.centerY(), shape.Y, shape.bottom())}};
                            }
                            TextBlocks::move(note.Text, note.Bounds.centerX() - note.Text.Bounds.Width / 2,
                                             note.Bounds.centerY() - note.Text.Bounds.Height / 2);
                            result.Width = std::max(result.Width, note.Bounds.right() + graphOptions.Margin);
                            result.Height = std::max(result.Height, note.Bounds.bottom() + graphOptions.Margin);
                            result.Notes.push_back(std::move(note));
                        }
                    }
                }
                for (std::size_t e = 0; e < lines.size(); ++e) {
                    TransitionLayout &line = lines[e];
                    const GraphRoute &route = geometry.Edges[e];
                    line.Points = route.Points;
                    if (line.Points.size() >= 2) {
                        reach(line.Points.front(), shapes[at(graph.Edges[e].From)]);
                        reach(line.Points.back(), shapes[at(graph.Edges[e].To)]);
                    }
                    centre(line.Label, route.Label);
                    result.Transitions.push_back(std::move(line));
                }
                return result;
            }

            /**
             * Lengthens the end of a transition from the border of the node to the border of the shape inside it (the
             * node may be larger, and the point of a circle or diamond is in its middle).
             */
            static void reach(Point &end, const Rect &shape) {
                if (end.Y < shape.Y) end.Y = shape.Y;
                if (end.Y > shape.bottom()) end.Y = shape.bottom();
                if (end.X < shape.X) end.X = shape.X;
                if (end.X > shape.right()) end.X = shape.right();
            }
        };
    }

    StateLayout layoutStateDiagram(const StateDiagram &diagram, const TextMeasurer &measurer,
                                   const LayoutOptions &options) {
        return Builder(diagram, measurer, options).build();
    }
}
