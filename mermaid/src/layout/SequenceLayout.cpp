/**
 * Layout of a sequence diagram: first the columns (horizontal distances from the widths of all texts), then one pass
 * over the events from top to bottom. Nothing is recursive and the work is linear in the size of the diagram.
 */

#include "mermaid/Layout.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr double BoxPadding = 10;
        constexpr double NoteOverhang = 25;
        constexpr double MinimumNoteWidth = 80;
        constexpr double SelfLoopWidth = 40;
        constexpr double SelfLoopHeight = 24;
        constexpr double CrossSize = 8;
        constexpr double CentralRadius = 5;
        constexpr double HeadLength = 10;
        constexpr double MinimumBar = 14;
        constexpr double FramePadding = 10;

        /** Horizontal range, empty at first. */
        struct Span {
            double Left = std::numeric_limits<double>::max();
            double Right = std::numeric_limits<double>::lowest();

            bool empty() const { return Left > Right; }

            void add(double left, double right) {
                Left = std::min(Left, left);
                Right = std::max(Right, right);
            }

            void add(const Rect &rect) { add(rect.X, rect.right()); }
        };

        std::string_view keywordOf(BlockKind kind) {
            switch (kind) {
                case BlockKind::Loop: return "loop";
                case BlockKind::Opt: return "opt";
                case BlockKind::Break: return "break";
                case BlockKind::Alt: return "alt";
                case BlockKind::Par: return "par";
                case BlockKind::ParOver: return "par";
                case BlockKind::Critical: return "critical";
                case BlockKind::Rect: return "";
            }
            return "";
        }

        std::size_t characterLength(const std::string &text, std::size_t position) {
            std::size_t end = position + 1;
            while (end < text.size() && (static_cast<unsigned char>(text[end]) & 0xC0) == 0x80) {
                ++end;
            }
            return end - position;
        }

        class Builder {
        public:
            Builder(const Diagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options)
                    : diagram(diagram), measurer(measurer), options(options) {}

            Layout build() {
                prepareParticipants();
                prepareColumns();
                placeHeader();
                placeEvents();
                placeFooter();
                finish();
                return std::move(layout);
            }

        private:
            struct Column {
                int Participant = 0;
                TextBlock Label;
                double Width = 0;
                double Height = 0;
                double HalfWidth = 0;  ///< Space needed around the lifeline.
            };

            struct Bar {
                std::size_t Index;  ///< In layout.Activations.
            };

            struct Frame {
                BlockKind Kind = BlockKind::Loop;
                std::size_t Index = 0;  ///< In layout.Fragments or layout.Backgrounds.
                Span Content;
                double MinimumWidth = 0;
            };

            TextSize size(std::string_view line, TextRole role) const {
                TextSize result = measurer.measure(line, role);
                const auto sane = [](double value) {
                    return std::isfinite(value) && value > 0 ? std::min(value, 1e9) : 0.0;
                };
                result.Width = sane(result.Width);
                result.Height = sane(result.Height);
                return result;
            }

            /** Greedy line breaking of one line. */
            void wrapLine(const std::string &line, TextRole role, std::vector<std::string> &lines) const {
                const double limit = std::max(options.WrapWidth, 1.0);
                const double space = size(" ", role).Width;
                std::string current;
                double width = 0;
                const auto flush = [&]() {
                    if (!current.empty()) {
                        lines.push_back(current);
                        current.clear();
                        width = 0;
                    }
                };
                for (std::size_t start = 0; start < line.size();) {
                    std::size_t end = line.find(' ', start);
                    if (end == std::string::npos) end = line.size();
                    const std::string word = line.substr(start, end - start);
                    start = end + 1;
                    if (word.empty()) continue;
                    const double wordWidth = size(word, role).Width;
                    if (!current.empty() && width + space + wordWidth > limit) {
                        flush();
                    }
                    if (wordWidth <= limit) {
                        width += (current.empty() ? 0 : space) + wordWidth;
                        current += (current.empty() ? "" : " ") + word;
                        continue;
                    }
                    // A word longer than the line is cut between characters.
                    for (std::size_t i = 0; i < word.size();) {
                        const std::size_t length = characterLength(word, i);
                        const std::string character = word.substr(i, length);
                        const double characterWidth = size(character, role).Width;
                        if (width + characterWidth > limit) flush();
                        current += character;
                        width += characterWidth;
                        i += length;
                    }
                }
                flush();
            }

            /** Lines and size of a text; its position is (0, 0). Empty text has no lines and no size. */
            TextBlock text(const std::string &value, TextRole role, bool wrap = false) const {
                TextBlock block;
                block.Role = role;
                block.LineHeight = size("Ag", role).Height;
                if (value.empty()) {
                    return block;
                }
                for (std::size_t start = 0; start <= value.size();) {
                    std::size_t end = value.find('\n', start);
                    if (end == std::string::npos) end = value.size();
                    const std::string line = value.substr(start, end - start);
                    if (wrap) {
                        wrapLine(line, role, block.Lines);
                    } else {
                        block.Lines.push_back(line);
                    }
                    start = end + 1;
                }
                for (const std::string &line : block.Lines) {
                    block.Bounds.Width = std::max(block.Bounds.Width, size(line, role).Width);
                }
                block.Bounds.Height = static_cast<double>(block.Lines.size()) * block.LineHeight;
                return block;
            }

            static void move(TextBlock &block, double x, double y) {
                block.Bounds.X = x;
                block.Bounds.Y = y;
            }

            bool valid(int participant) const {
                return participant >= 0 && participant < static_cast<int>(diagram.Participants.size());
            }

            // ------------------------------------------------------------------------------------------------ columns

            void prepareParticipants() {
                const auto count = static_cast<int>(diagram.Participants.size());
                const auto boxes = static_cast<int>(diagram.Boxes.size());
                std::vector<std::vector<int>> members(diagram.Boxes.size());
                for (int i = 0; i < count; ++i) {
                    const int box = diagram.Participants[i].Box;
                    if (box >= 0 && box < boxes) members[box].push_back(i);
                }
                // The members of a box stand next to each other, at the place of its first member.
                columnOf.assign(diagram.Participants.size(), 0);
                std::vector<bool> placed(diagram.Boxes.size(), false);
                const auto append = [&](int participant) {
                    const Participant &source = diagram.Participants[participant];
                    Column column;
                    column.Participant = participant;
                    column.Label = text(source.Label.empty() ? source.Id : source.Label, TextRole::Participant,
                                        source.Wrap);
                    const double pad = options.ParticipantPadding;
                    const double textHeight = std::max(column.Label.Bounds.Height, column.Label.LineHeight);
                    if (source.Type == ParticipantType::Participant) {
                        column.Width = std::max(options.MinimumParticipantWidth, column.Label.Bounds.Width + 2 * pad);
                        column.Height = textHeight + 2 * pad;
                    } else {
                        column.Width = std::max({options.MinimumParticipantWidth * 0.7,
                                                 column.Label.Bounds.Width + pad, options.IconSize * 1.6});
                        column.Height = options.IconSize + 4 + textHeight;
                    }
                    column.HalfWidth = column.Width / 2;
                    columnOf[participant] = static_cast<int>(columns.size());
                    columns.push_back(std::move(column));
                };
                for (int i = 0; i < count; ++i) {
                    const int box = diagram.Participants[i].Box;
                    if (box < 0 || box >= boxes) {
                        append(i);
                    } else if (!placed[box]) {
                        placed[box] = true;
                        for (const int member : members[box]) append(member);
                    }
                }
                boxFirst.assign(diagram.Boxes.size(), -1);
                boxLast.assign(diagram.Boxes.size(), -1);
                boxLabels.clear();
                for (int box = 0; box < boxes; ++box) {
                    boxLabels.push_back(text(diagram.Boxes[box].Label, TextRole::Fragment));
                    if (members[box].empty()) continue;
                    boxFirst[box] = columnOf[members[box].front()];
                    boxLast[box] = columnOf[members[box].back()];
                    if (boxFirst[box] == boxLast[box]) {
                        Column &only = columns[boxFirst[box]];
                        only.HalfWidth = std::max(only.HalfWidth, boxLabels[box].Bounds.Width / 2);
                    }
                }
            }

            /** The lifelines of the columns a < b need at least this distance. */
            void need(int a, int b, double distance) {
                if (a > b) std::swap(a, b);
                if (a >= 0 && b < static_cast<int>(columns.size()) && a != b) {
                    constraints[b].push_back({a, distance});
                }
            }

            TextBlock messageText(const Message &message) const {
                return text(message.Text, TextRole::Message, message.Wrap);
            }

            double numberDiameter(const std::string &number) const {
                if (number.empty()) return 0;
                const TextSize value = size(number, TextRole::Number);
                return std::max(value.Width, value.Height) + 4;
            }

            void prepareColumns() {
                const auto count = static_cast<int>(columns.size());
                constraints.assign(columns.size(), {});
                for (int i = 0; i + 1 < count; ++i) {
                    double distance = columns[i].HalfWidth + columns[i + 1].HalfWidth + options.ParticipantGap;
                    const int left = diagram.Participants[columns[i].Participant].Box;
                    const int right = diagram.Participants[columns[i + 1].Participant].Box;
                    if (left != right) distance += 2 * BoxPadding;
                    need(i, i + 1, distance);
                }
                for (std::size_t box = 0; box < diagram.Boxes.size(); ++box) {
                    const int first = boxFirst[box];
                    const int last = boxLast[box];
                    if (first < 0 || first == last) continue;
                    need(first, last, boxLabels[box].Bounds.Width - columns[first].HalfWidth
                                      - columns[last].HalfWidth);
                }
                const double pad = options.TextPadding;
                const double bar = options.ActivationWidth;
                for (const Event &event : diagram.Events) {
                    if (event.Kind == EventKind::Message) {
                        const Message &message = event.Message;
                        if (!valid(message.From) || !valid(message.To)) continue;
                        const int from = columnOf[message.From];
                        const int to = columnOf[message.To];
                        const double width = messageText(message).Bounds.Width + 2 * numberDiameter(message.Number);
                        if (from == to) {
                            need(from, from + 1, std::max(width + pad, SelfLoopWidth) + 2 * pad + 2 * bar);
                        } else {
                            double distance = width + 2 * pad + 2 * bar;
                            if (message.Creates) distance += columns[to].Width / 2;
                            need(from, to, distance);
                        }
                    } else if (event.Kind == EventKind::Note) {
                        const Note &note = event.Note;
                        if (!valid(note.First)) continue;
                        const double width = noteWidth(text(note.Text, TextRole::Note, note.Wrap));
                        const int first = columnOf[note.First];
                        if (note.Position == NotePosition::LeftOf) {
                            need(first - 1, first, width + pad + 2 * bar);
                        } else if (note.Position == NotePosition::RightOf) {
                            need(first, first + 1, width + pad + 2 * bar);
                        } else if (valid(note.Second) && note.Second != note.First) {
                            need(first, columnOf[note.Second], width - 2 * NoteOverhang);
                        } else {
                            need(first - 1, first, width / 2 + pad);
                            need(first, first + 1, width / 2 + pad);
                        }
                    }
                }
                positions.assign(columns.size(), 0);
                for (int i = 1; i < count; ++i) {
                    double position = positions[i - 1];
                    for (const auto &[other, distance] : constraints[i]) {
                        position = std::max(position, positions[other] + distance);
                    }
                    positions[i] = position;
                }
            }

            double noteWidth(const TextBlock &block) const {
                return std::max(MinimumNoteWidth, block.Bounds.Width + 2 * options.TextPadding);
            }

            // ------------------------------------------------------------------------------------------------- header

            /** Box and label of one participant with its top at y. */
            ParticipantShape shape(int column, double top) const {
                const Column &source = columns[column];
                const Participant &participant = diagram.Participants[source.Participant];
                ParticipantShape result;
                result.Bounds = {positions[column] - source.Width / 2, top, source.Width, source.Height};
                result.Label = source.Label;
                const double labelX = positions[column] - result.Label.Bounds.Width / 2;
                if (participant.Type == ParticipantType::Participant) {
                    move(result.Label, labelX, top + (source.Height - result.Label.Bounds.Height) / 2);
                } else {
                    const double icon = options.IconSize;
                    result.Icon = {positions[column] - icon / 2, top, icon, icon};
                    move(result.Label, labelX, top + icon + 4);
                }
                return result;
            }

            void placeHeader() {
                title = text(diagram.Title, TextRole::Title);
                boxTop = title.Bounds.Height > 0 ? title.Bounds.Height + options.RowGap : 0;
                double boxHeader = 0;
                for (std::size_t box = 0; box < diagram.Boxes.size(); ++box) {
                    if (boxFirst[box] >= 0) {
                        boxHeader = std::max(boxHeader, boxLabels[box].Bounds.Height + BoxPadding);
                    }
                }
                double headerHeight = 0;
                for (const Column &column : columns) {
                    if (!diagram.Participants[column.Participant].Created) {
                        headerHeight = std::max(headerHeight, column.Height);
                    }
                }
                const double headerTop = boxTop + boxHeader;
                y = headerTop + headerHeight;
                for (int i = 0; i < static_cast<int>(columns.size()); ++i) {
                    const Participant &participant = diagram.Participants[columns[i].Participant];
                    ParticipantLayout result;
                    result.Participant = columns[i].Participant;
                    result.Type = participant.Type;
                    result.LifelineX = positions[i];
                    if (!participant.Created) {
                        result.Top = shape(i, y - columns[i].Height);
                        result.LifelineStart = y;
                    }
                    layout.Participants.push_back(std::move(result));
                }
                bars.assign(columns.size(), {});
                created.assign(columns.size(), false);
                ended.assign(columns.size(), false);
            }

            // ------------------------------------------------------------------------------------------------- events

            void cover(double left, double right) {
                if (!frames.empty()) frames.back().Content.add(left, right);
            }

            /** Where a line leaves or reaches the lifeline of the column, with `depth` bars on it. */
            double edge(int column, std::size_t depth, bool towardsRight) const {
                const double x = positions[column];
                if (depth == 0) return x;
                const double half = options.ActivationWidth / 2;
                return towardsRight ? x + half + static_cast<double>(depth - 1) * half : x - half;
            }

            void placeEvents() {
                for (std::size_t i = 0; i < diagram.Events.size(); ++i) {
                    const Event &event = diagram.Events[i];
                    switch (event.Kind) {
                        case EventKind::Message:
                            placeMessage(i);
                            break;
                        case EventKind::Note:
                            placeNote(event.Note);
                            break;
                        case EventKind::Activate:
                            if (valid(event.Participant)) startBar(columnOf[event.Participant]);
                            break;
                        case EventKind::Deactivate:
                            if (valid(event.Participant)) endBar(columnOf[event.Participant]);
                            break;
                        case EventKind::BlockStart:
                            startBlock(event);
                            break;
                        case EventKind::BlockSection:
                            placeSection(event);
                            break;
                        case EventKind::BlockEnd:
                            endBlock();
                            break;
                    }
                }
                while (!frames.empty()) endBlock();
            }

            void placeMessage(std::size_t index) {
                const Message &message = diagram.Events[index].Message;
                if (!valid(message.From) || !valid(message.To)) return;
                const int from = columnOf[message.From];
                const int to = columnOf[message.To];

                // Bars started by this message (`+`) already count for the arrow head.
                std::size_t targetDepth = bars[to].size();
                for (std::size_t next = index + 1; next < diagram.Events.size(); ++next) {
                    const Event &event = diagram.Events[next];
                    if (event.Kind != EventKind::Activate || event.Participant != message.To) break;
                    ++targetDepth;
                }

                MessageLayout result;
                result.From = message.From;
                result.To = message.To;
                result.Style = message.Style;
                result.HeadAtTarget = message.HeadAtTarget;
                result.HeadAtSource = message.HeadAtSource;
                result.CentralAtSource = message.CentralAtSource;
                result.CentralAtTarget = message.CentralAtTarget;
                result.Number = message.Number;
                result.Text = messageText(message);
                result.Self = from == to;
                const double textHeight = std::max(result.Text.Bounds.Height, result.Text.LineHeight * 0.5);
                const double diameter = numberDiameter(message.Number);
                const double top = y + options.RowGap;
                double lineY = top + std::max(textHeight + 4, diameter / 2);
                const bool creates = message.Creates && from != to && !created[to];
                if (creates) lineY = std::max(lineY, top + columns[to].Height / 2);

                if (result.Self) {
                    const std::size_t depth = std::max(bars[from].size(), std::size_t(1)) - 1;
                    const double startDepth = bars[from].empty() ? 0 : static_cast<double>(depth);
                    result.Start = {edge(from, bars[from].size(), true), lineY};
                    result.End = {edge(from, targetDepth, true), lineY + SelfLoopHeight};
                    result.LoopRight = std::max(result.Start.X, result.End.X) + SelfLoopWidth
                                       + startDepth * options.ActivationWidth / 2;
                    move(result.Text, positions[from] + options.TextPadding + diameter / 2
                                      + options.ActivationWidth,
                         lineY - 3 - result.Text.Bounds.Height);
                    cover(positions[from] - diameter / 2, std::max(result.LoopRight, result.Text.Bounds.right()));
                } else {
                    const bool right = to > from;
                    result.Start = {edge(from, bars[from].size(), right), lineY};
                    result.End = {edge(to, targetDepth, !right), lineY};
                    if (creates) {
                        result.End.X = positions[to] + (right ? -1 : 1) * columns[to].Width / 2;
                    }
                    // Keep the cross of a destroyed participant free.
                    for (const int destroyed : message.Destroys) {
                        if (!valid(destroyed)) continue;
                        const double gap = (right ? 1 : -1) * (CrossSize + 1);
                        if (columnOf[destroyed] == to) result.End.X -= gap;
                        if (columnOf[destroyed] == from) result.Start.X += gap;
                    }
                    const double middle = (result.Start.X + result.End.X) / 2;
                    move(result.Text, middle - result.Text.Bounds.Width / 2, lineY - 3 - result.Text.Bounds.Height);
                    cover(std::min({result.Start.X, result.End.X, result.Text.Bounds.X}) - diameter / 2,
                          std::max({result.Start.X, result.End.X, result.Text.Bounds.right()}) + diameter / 2);
                }
                if (diameter > 0) {
                    // The number stands at the source, behind an arrow head or circle that is already there.
                    double offset = 0;
                    if (message.HeadAtSource != ArrowHead::None) offset = HeadLength + diameter / 2;
                    else if (message.CentralAtSource) offset = CentralRadius + diameter / 2;
                    const double center = result.Start.X + (!result.Self && to < from ? -offset : offset);
                    result.NumberBounds = {center - diameter / 2, lineY - diameter / 2, diameter, diameter};
                }
                y = result.End.Y;
                lastMessageY = y;
                if (diameter > 0) y = std::max(y, lineY + diameter / 2);

                if (creates) {
                    created[to] = true;
                    ParticipantLayout &participant = layout.Participants[to];
                    participant.Top = shape(to, lineY - columns[to].Height / 2);
                    participant.LifelineStart = participant.Top.Bounds.bottom();
                    cover(participant.Top.Bounds.X, participant.Top.Bounds.right());
                    y = std::max(y, participant.LifelineStart);
                }
                layout.Messages.push_back(std::move(result));
                for (const int destroyed : message.Destroys) {
                    if (!valid(destroyed)) continue;
                    const int column = columnOf[destroyed];
                    if (ended[column]) continue;
                    while (!bars[column].empty()) closeBar(column, lineY);
                    ended[column] = true;
                    layout.Participants[column].Destroyed = true;
                    layout.Participants[column].LifelineEnd = layout.Messages.back().End.Y;
                    cover(positions[column] - CrossSize, positions[column] + CrossSize);
                    y = std::max(y, layout.Participants[column].LifelineEnd + CrossSize);
                }
            }

            void startBar(int column) {
                ActivationLayout bar;
                bar.Participant = columns[column].Participant;
                bar.Depth = static_cast<int>(bars[column].size());
                const double start = lastMessageY >= 0 ? lastMessageY : y;
                const double width = options.ActivationWidth;
                bar.Bounds = {positions[column] - width / 2 + bar.Depth * width / 2, start, width, 0};
                cover(bar.Bounds.X, bar.Bounds.right());
                bars[column].push_back({layout.Activations.size()});
                layout.Activations.push_back(bar);
            }

            void closeBar(int column, double end) {
                Rect &bounds = layout.Activations[bars[column].back().Index].Bounds;
                bounds.Height = std::max(end - bounds.Y, MinimumBar);
                y = std::max(y, bounds.bottom());
                bars[column].pop_back();
            }

            void endBar(int column) {
                if (!bars[column].empty()) {
                    closeBar(column, lastMessageY >= 0 ? lastMessageY : y);
                }
            }

            void placeNote(const Note &note) {
                if (!valid(note.First)) return;
                NoteLayout result;
                result.Text = text(note.Text, TextRole::Note, note.Wrap);
                const double pad = options.TextPadding;
                double width = noteWidth(result.Text);
                const double height = std::max(result.Text.Bounds.Height, result.Text.LineHeight) + 2 * pad;
                const int first = columnOf[note.First];
                const double top = y + options.RowGap;
                double left = 0;
                if (note.Position == NotePosition::LeftOf) {
                    left = edge(first, bars[first].size(), false) - pad - width;
                } else if (note.Position == NotePosition::RightOf) {
                    left = edge(first, bars[first].size(), true) + pad;
                } else if (valid(note.Second) && note.Second != note.First) {
                    const int second = columnOf[note.Second];
                    const double a = std::min(positions[first], positions[second]) - NoteOverhang;
                    const double b = std::max(positions[first], positions[second]) + NoteOverhang;
                    width = std::max(width, b - a);
                    left = (a + b - width) / 2;
                } else {
                    left = positions[first] - width / 2;
                }
                result.Bounds = {left, top, width, height};
                move(result.Text, result.Bounds.centerX() - result.Text.Bounds.Width / 2,
                     result.Bounds.centerY() - result.Text.Bounds.Height / 2);
                cover(left, left + width);
                y = result.Bounds.bottom();
                lastMessageY = -1;
                layout.Notes.push_back(std::move(result));
            }

            TextBlock condition(const Event &event) const {
                return text(event.Label.empty() ? std::string() : "[" + event.Label + "]", TextRole::Fragment,
                            event.Wrap);
            }

            void startBlock(const Event &event) {
                Frame frame;
                frame.Kind = event.Block;
                const double top = y + options.RowGap;
                const auto depth = static_cast<int>(frames.size());
                if (event.Block == BlockKind::Rect) {
                    frame.Index = layout.Backgrounds.size();
                    layout.Backgrounds.push_back({depth, {0, top, 0, 0}, event.Color});
                    y = top;
                } else {
                    FragmentLayout fragment;
                    fragment.Kind = event.Block;
                    fragment.Depth = depth;
                    fragment.Bounds.Y = top;
                    fragment.Keyword = text(std::string(keywordOf(event.Block)), TextRole::Fragment);
                    fragment.Tab = {0, top, fragment.Keyword.Bounds.Width + 2 * options.TextPadding,
                                    fragment.Keyword.LineHeight + 6};
                    fragment.Condition = condition(event);
                    fragment.Condition.Bounds.Y = top + 3;
                    frame.MinimumWidth = fragment.Tab.Width + fragment.Condition.Bounds.Width + 3 * options.TextPadding;
                    y = top + std::max(fragment.Tab.Height, fragment.Condition.Bounds.Height + 6);
                    frame.Index = layout.Fragments.size();
                    layout.Fragments.push_back(std::move(fragment));
                }
                lastMessageY = -1;
                frames.push_back(frame);
            }

            void placeSection(const Event &event) {
                if (frames.empty() || frames.back().Kind == BlockKind::Rect) return;
                SectionLayout section;
                section.Y = y + options.RowGap;
                section.Label = condition(event);
                section.Label.Bounds.Y = section.Y + 3;
                frames.back().MinimumWidth = std::max(frames.back().MinimumWidth,
                                                      section.Label.Bounds.Width + 2 * options.TextPadding);
                y = section.Y + (section.Label.Bounds.Height > 0 ? section.Label.Bounds.Height + 3 : 0);
                lastMessageY = -1;
                layout.Fragments[frames.back().Index].Sections.push_back(std::move(section));
            }

            void endBlock() {
                if (frames.empty()) return;
                Frame frame = frames.back();
                frames.pop_back();
                const double bottom = y + options.RowGap;
                Span span = frame.Content;
                if (span.empty()) {
                    // An empty block spans all participants.
                    if (positions.empty()) span.add(0, 0);
                    else span.add(positions.front(), positions.back());
                }
                const double left = span.Left - FramePadding;
                const double width = std::max(span.Right + FramePadding - left, frame.MinimumWidth);
                Rect *bounds = nullptr;
                if (frame.Kind == BlockKind::Rect) {
                    bounds = &layout.Backgrounds[frame.Index].Bounds;
                } else {
                    FragmentLayout &fragment = layout.Fragments[frame.Index];
                    bounds = &fragment.Bounds;
                    fragment.Tab.X = left;
                    move(fragment.Keyword, left + options.TextPadding, fragment.Tab.Y + 3);
                    fragment.Condition.Bounds.X = fragment.Tab.right() + options.TextPadding;
                    for (SectionLayout &section : fragment.Sections) {
                        section.Label.Bounds.X = left + (width - section.Label.Bounds.Width) / 2;
                    }
                }
                bounds->X = left;
                bounds->Width = width;
                bounds->Height = std::max(bottom - bounds->Y, 0.0);
                cover(left, left + width);
                y = bottom;
                lastMessageY = -1;
            }

            // ------------------------------------------------------------------------------------------------- footer

            void placeFooter() {
                const double bottomTop = y + 2 * options.RowGap;
                double bottom = bottomTop;
                for (int i = 0; i < static_cast<int>(columns.size()); ++i) {
                    ParticipantLayout &participant = layout.Participants[i];
                    const Participant &source = diagram.Participants[columns[i].Participant];
                    if (source.Created && !created[i]) {
                        // No creating message (hand made model): the participant stands at the top after all.
                        participant.Top = shape(i, boxTop);
                        participant.LifelineStart = participant.Top.Bounds.bottom();
                        bottom = std::max(bottom, participant.LifelineStart);
                    }
                    if (!ended[i]) {
                        participant.LifelineEnd = std::max(bottomTop, participant.LifelineStart);
                        if (options.MirrorParticipants) {
                            participant.HasBottom = true;
                            participant.Bottom = shape(i, participant.LifelineEnd);
                            bottom = std::max(bottom, participant.Bottom.Bounds.bottom());
                        }
                    }
                    while (!bars[i].empty()) closeBar(i, participant.LifelineEnd);
                }
                for (std::size_t box = 0; box < diagram.Boxes.size(); ++box) {
                    if (boxFirst[box] < 0) continue;
                    BoxLayout result;
                    const Column &first = columns[boxFirst[box]];
                    const Column &last = columns[boxLast[box]];
                    const double left = positions[boxFirst[box]] - first.HalfWidth - BoxPadding;
                    const double right = positions[boxLast[box]] + last.HalfWidth + BoxPadding;
                    result.Bounds = {left, boxTop, right - left, bottom + BoxPadding - boxTop};
                    result.Label = boxLabels[box];
                    move(result.Label, result.Bounds.centerX() - result.Label.Bounds.Width / 2,
                         boxTop + BoxPadding / 2);
                    result.Color = diagram.Boxes[box].Color;
                    layout.Boxes.push_back(std::move(result));
                }
            }

            // ------------------------------------------------------------------------------------------------- bounds

            /** Calls the function with every rectangle of the layout, except the title. */
            template<typename Function>
            void forEachRect(Function function) {
                const auto block = [&](TextBlock &value) { function(value.Bounds); };
                for (BoxLayout &box : layout.Boxes) {
                    function(box.Bounds);
                    block(box.Label);
                }
                for (BackgroundLayout &background : layout.Backgrounds) function(background.Bounds);
                for (ActivationLayout &activation : layout.Activations) function(activation.Bounds);
                for (FragmentLayout &fragment : layout.Fragments) {
                    function(fragment.Bounds);
                    function(fragment.Tab);
                    block(fragment.Keyword);
                    block(fragment.Condition);
                    for (SectionLayout &section : fragment.Sections) block(section.Label);
                }
                for (NoteLayout &note : layout.Notes) {
                    function(note.Bounds);
                    block(note.Text);
                }
            }

            void finish() {
                Span horizontal;
                double top = 0;
                double bottom = 0;
                const auto include = [&](const Rect &rect) {
                    horizontal.add(rect);
                    top = std::min(top, rect.Y);
                    bottom = std::max(bottom, rect.bottom());
                };
                forEachRect(include);
                for (const ParticipantLayout &participant : layout.Participants) {
                    include(participant.Top.Bounds);
                    include(participant.Top.Label.Bounds);
                    if (participant.HasBottom) {
                        include(participant.Bottom.Bounds);
                        include(participant.Bottom.Label.Bounds);
                    }
                    include({participant.LifelineX - CrossSize, participant.LifelineStart, 2 * CrossSize,
                             participant.LifelineEnd - participant.LifelineStart + CrossSize});
                }
                for (const MessageLayout &message : layout.Messages) {
                    include(message.Text.Bounds);
                    if (message.NumberBounds.Width > 0) include(message.NumberBounds);
                    for (const Point &point : {message.Start, message.End}) {
                        include({point.X - CentralRadius, point.Y - CrossSize, 2 * CentralRadius, 2 * CrossSize});
                    }
                    if (message.Self) include({message.LoopRight, message.Start.Y, 0, 0});
                }
                if (horizontal.empty()) horizontal.add(0, 0);
                if (!title.Lines.empty()) {
                    move(title, (horizontal.Left + horizontal.Right - title.Bounds.Width) / 2, 0);
                    include(title.Bounds);
                }

                const double dx = options.Margin - horizontal.Left;
                const double dy = options.Margin - top;
                const auto shift = [&](Rect &rect) {
                    rect.X += dx;
                    rect.Y += dy;
                };
                forEachRect(shift);
                for (ParticipantLayout &participant : layout.Participants) {
                    shift(participant.Top.Bounds);
                    shift(participant.Top.Icon);
                    shift(participant.Top.Label.Bounds);
                    shift(participant.Bottom.Bounds);
                    shift(participant.Bottom.Icon);
                    shift(participant.Bottom.Label.Bounds);
                    participant.LifelineX += dx;
                    participant.LifelineStart += dy;
                    participant.LifelineEnd += dy;
                }
                for (FragmentLayout &fragment : layout.Fragments) {
                    for (SectionLayout &section : fragment.Sections) section.Y += dy;
                }
                for (MessageLayout &message : layout.Messages) {
                    shift(message.Text.Bounds);
                    shift(message.NumberBounds);
                    message.Start.X += dx;
                    message.Start.Y += dy;
                    message.End.X += dx;
                    message.End.Y += dy;
                    message.LoopRight += dx;
                }
                shift(title.Bounds);
                layout.Title = title;
                layout.Width = horizontal.Right - horizontal.Left + 2 * options.Margin;
                layout.Height = bottom - top + 2 * options.Margin;
            }

            const Diagram &diagram;
            const TextMeasurer &measurer;
            const LayoutOptions &options;
            Layout layout;

            std::vector<Column> columns;
            std::vector<int> columnOf;      ///< Participant index to column.
            std::vector<double> positions;  ///< Lifeline x per column.
            std::vector<std::vector<std::pair<int, double>>> constraints;
            std::vector<int> boxFirst;
            std::vector<int> boxLast;
            std::vector<TextBlock> boxLabels;

            TextBlock title;
            double boxTop = 0;
            double y = 0;
            double lastMessageY = -1;  ///< Line of the message just placed, -1 after other rows.
            std::vector<std::vector<Bar>> bars;
            std::vector<bool> created;
            std::vector<bool> ended;
            std::vector<Frame> frames;
        };
    }

    Layout layoutSequenceDiagram(const Diagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options) {
        return Builder(diagram, measurer, options).build();
    }
}
