#include "DiagramBuilder.h"

#include "Text.h"
#include "mermaid/Color.h"

#include <algorithm>

namespace StructuraSystems::Mermaid {
    namespace {
        using P = MermaidSequenceParser;

        constexpr std::int64_t LargestNumber = 100'000'000'000'000;

        /** Value of a NUM token in hundredths. */
        std::int64_t hundredths(const std::string &text) {
            std::int64_t value = 0;
            std::size_t i = 0;
            for (; i < text.size() && text[i] != '.'; ++i) {
                value = std::min(value * 10 + (text[i] - '0') * 100, LargestNumber);
            }
            std::int64_t scale = 10;
            for (++i; i < text.size() && scale > 0; ++i, scale /= 10) {
                value += (text[i] - '0') * scale;
            }
            return std::min(value, LargestNumber);
        }

        std::string formatNumber(std::int64_t value) {
            std::string result = std::to_string(value / 100);
            const auto fraction = static_cast<int>(value % 100);
            if (fraction != 0) {
                result += '.';
                result += static_cast<char>('0' + fraction / 10);
                if (fraction % 10 != 0) {
                    result += static_cast<char>('0' + fraction % 10);
                }
            }
            return result;
        }

        const char *keywordOf(BlockKind kind) {
            switch (kind) {
                case BlockKind::Loop: return "loop";
                case BlockKind::Opt: return "opt";
                case BlockKind::Break: return "break";
                case BlockKind::Alt: return "alt";
                case BlockKind::Par: return "par";
                case BlockKind::ParOver: return "par_over";
                case BlockKind::Critical: return "critical";
                case BlockKind::Rect: return "rect";
            }
            return "";
        }

        /** Value of `key` in the YAML / JSON text between the braces of `@{ }`. */
        std::string configValue(const std::string &content, const std::string &key) {
            std::size_t position = 0;
            while ((position = content.find(key, position)) != std::string::npos) {
                std::size_t i = position + key.size();
                const bool startsKey = position == 0
                        || std::string_view(" \t\r\n,\"'{").find(content[position - 1]) != std::string_view::npos;
                position = i;
                if (i < content.size() && (content[i] == '"' || content[i] == '\'')) ++i;
                while (i < content.size() && (content[i] == ' ' || content[i] == '\t')) ++i;
                if (!startsKey || i >= content.size() || content[i] != ':') continue;
                ++i;
                while (i < content.size() && (content[i] == ' ' || content[i] == '\t')) ++i;
                if (i >= content.size()) break;
                const char quote = content[i];
                if (quote == '"' || quote == '\'') {
                    const std::size_t end = content.find(quote, i + 1);
                    return end == std::string::npos ? std::string() : content.substr(i + 1, end - i - 1);
                }
                const std::size_t end = content.find_first_of(",\n}", i);
                return std::string(Text::trimmed(std::string_view(content).substr(
                        i, end == std::string::npos ? std::string::npos : end - i)));
            }
            return {};
        }

        struct ArrowStyle {
            LineStyle Style;
            ArrowHead Target;
            ArrowHead Source;
        };

        ArrowStyle styleOf(std::size_t token) {
            using L = LineStyle;
            using H = ArrowHead;
            switch (token) {
                case P::SOLID_ARROW: return {L::Solid, H::Filled, H::None};
                case P::BIDIRECTIONAL_SOLID_ARROW: return {L::Solid, H::Filled, H::Filled};
                case P::DOTTED_ARROW: return {L::Dotted, H::Filled, H::None};
                case P::BIDIRECTIONAL_DOTTED_ARROW: return {L::Dotted, H::Filled, H::Filled};
                case P::SOLID_OPEN_ARROW: return {L::Solid, H::None, H::None};
                case P::DOTTED_OPEN_ARROW: return {L::Dotted, H::None, H::None};
                case P::SOLID_CROSS: return {L::Solid, H::Cross, H::None};
                case P::DOTTED_CROSS: return {L::Dotted, H::Cross, H::None};
                case P::SOLID_POINT: return {L::Solid, H::Async, H::None};
                case P::DOTTED_POINT: return {L::Dotted, H::Async, H::None};
                case P::SOLID_ARROW_TOP_DOTTED: return {L::Dotted, H::HalfTop, H::None};
                case P::SOLID_ARROW_BOTTOM_DOTTED: return {L::Dotted, H::HalfBottom, H::None};
                case P::STICK_ARROW_TOP_DOTTED: return {L::Dotted, H::StickTop, H::None};
                case P::STICK_ARROW_BOTTOM_DOTTED: return {L::Dotted, H::StickBottom, H::None};
                case P::SOLID_ARROW_TOP_REVERSE_DOTTED: return {L::Dotted, H::None, H::HalfTop};
                case P::SOLID_ARROW_BOTTOM_REVERSE_DOTTED: return {L::Dotted, H::None, H::HalfBottom};
                case P::STICK_ARROW_TOP_REVERSE_DOTTED: return {L::Dotted, H::None, H::StickTop};
                case P::STICK_ARROW_BOTTOM_REVERSE_DOTTED: return {L::Dotted, H::None, H::StickBottom};
                case P::SOLID_ARROW_TOP: return {L::Solid, H::HalfTop, H::None};
                case P::SOLID_ARROW_BOTTOM: return {L::Solid, H::HalfBottom, H::None};
                case P::STICK_ARROW_TOP: return {L::Solid, H::StickTop, H::None};
                case P::STICK_ARROW_BOTTOM: return {L::Solid, H::StickBottom, H::None};
                case P::SOLID_ARROW_TOP_REVERSE: return {L::Solid, H::None, H::HalfTop};
                case P::SOLID_ARROW_BOTTOM_REVERSE: return {L::Solid, H::None, H::HalfBottom};
                case P::STICK_ARROW_TOP_REVERSE: return {L::Solid, H::None, H::StickTop};
                case P::STICK_ARROW_BOTTOM_REVERSE: return {L::Solid, H::None, H::StickBottom};
                default: return {L::Solid, H::None, H::None};
            }
        }

        /** Text of a TXT token without the ':'. */
        std::string_view afterColon(const std::string &text) {
            return std::string_view(text).substr(text.empty() ? 0 : 1);
        }
    }

    DiagramBuilder::Place DiagramBuilder::placeOf(const antlr4::Token *token) {
        Place place;
        place.Line = static_cast<int>(token->getLine());
        place.Column = static_cast<int>(token->getCharPositionInLine());
        const std::size_t start = token->getStartIndex();
        const std::size_t stop = token->getStopIndex();
        place.Length = stop != static_cast<std::size_t>(-1) && stop >= start ? static_cast<int>(stop - start + 1) : 1;
        return place;
    }

    void DiagramBuilder::report(Severity level, const Place &place, const std::string &message) {
        constexpr std::size_t maximumProblems = 1000;
        if (result.Problems.size() < maximumProblems) {
            result.Problems.push_back({level, place.Line, place.Column, place.Length, message});
        } else if (result.Problems.size() == maximumProblems) {
            result.Problems.push_back({Severity::Error, place.Line, place.Column, 0, "Too many problems"});
        }
    }

    void DiagramBuilder::report(Severity level, const antlr4::Token *token, const std::string &message) {
        report(level, placeOf(token), message);
    }

    std::string DiagramBuilder::label(std::string_view raw, bool &wrap) const {
        wrap = defaultWrap;
        return Text::decode(Text::takeWrapPrefix(raw, wrap));
    }

    void DiagramBuilder::reportMissingHeader(const antlr4::Token *token, int length) {
        if (headerSeen || headerReported) return;
        headerReported = true;
        Place place = placeOf(token);
        place.Length = length;
        report(Severity::Error, place, MissingHeaderMessage);
    }

    void DiagramBuilder::add(P::ItemContext *item) {
        if (dynamic_cast<P::HeaderItemContext *>(item) != nullptr) {
            if (headerSeen) {
                report(Severity::Error, item->getStart(), "'sequenceDiagram' is only allowed once, at the start");
            }
            headerSeen = true;
            return;
        }
        if (!headerSeen && !headerReported) {
            headerReported = true;
            report(Severity::Error, item->getStart(), MissingHeaderMessage);
        }
        if (!open.empty() && open.back().IsBox && dynamic_cast<P::ParticipantItemContext *>(item) == nullptr
            && dynamic_cast<P::EndItemContext *>(item) == nullptr) {
            report(Severity::Error, item->getStart(), "Only participants are allowed inside 'box'");
        }
        statement(item);
    }

    void DiagramBuilder::statement(P::ItemContext *item) {
        if (auto *c = dynamic_cast<P::MessageItemContext *>(item)) {
            message(c->message());
        } else if (auto *c = dynamic_cast<P::ParticipantItemContext *>(item)) {
            participantLine(c->participantLine(), false);
        } else if (auto *c = dynamic_cast<P::CreateItemContext *>(item)) {
            participantLine(c->participantLine(), true);
        } else if (auto *c = dynamic_cast<P::NoteItemContext *>(item)) {
            note(c->note());
        } else if (auto *c = dynamic_cast<P::ActivationItemContext *>(item)) {
            const int index = usedParticipant(c->activation()->actor());
            const int line = static_cast<int>(c->getStart()->getLine());
            if (c->activation()->ACTIVATE() != nullptr) {
                activate(index, line);
            } else {
                deactivate(index, c->activation()->actor()->getStart(), line);
            }
        } else if (auto *c = dynamic_cast<P::AutonumberItemContext *>(item)) {
            autonumber(c->autonumber());
        } else if (auto *c = dynamic_cast<P::MenuItemContext *>(item)) {
            menu(c->menu());
        } else if (dynamic_cast<P::TitleItemContext *>(item) != nullptr) {
            title(item->getStart());
        } else if (auto *c = dynamic_cast<P::AccTitleItemContext *>(item)) {
            if (c->ACC_TITLE_VALUE() != nullptr) {
                result.Diagram.AccTitle = Text::decode(c->ACC_TITLE_VALUE()->getText());
            }
        } else if (auto *c = dynamic_cast<P::AccDescrItemContext *>(item)) {
            if (c->ACC_DESCR_VALUE() != nullptr) {
                result.Diagram.AccDescription = Text::decode(c->ACC_DESCR_VALUE()->getText());
            }
        } else if (auto *c = dynamic_cast<P::AccDescrBlockItemContext *>(item)) {
            if (c->close == nullptr) {
                report(Severity::Error, c->getStart(), "'accDescr {' is not closed with '}'");
            }
            if (c->ACC_DESCR_MULTILINE_VALUE() != nullptr) {
                // Every line without its indentation.
                const std::string value = c->ACC_DESCR_MULTILINE_VALUE()->getText();
                std::string description;
                for (std::size_t start = 0; start <= value.size();) {
                    std::size_t lineEnd = value.find('\n', start);
                    if (lineEnd == std::string::npos) lineEnd = value.size();
                    const auto line = Text::trimmed(std::string_view(value).substr(start, lineEnd - start));
                    if (!line.empty()) {
                        if (!description.empty()) description += '\n';
                        description += line;
                    }
                    start = lineEnd + 1;
                }
                result.Diagram.AccDescription = description;
            }
        } else if (auto *c = dynamic_cast<P::BoxItemContext *>(item)) {
            box(c);
        } else if (auto *c = dynamic_cast<P::BlockItemContext *>(item)) {
            block(c);
        } else if (auto *c = dynamic_cast<P::SectionItemContext *>(item)) {
            section(c);
        } else if (dynamic_cast<P::EndItemContext *>(item) != nullptr) {
            end(item->getStart());
        }
    }

    int DiagramBuilder::participant(const std::string &id, const antlr4::Token *token) {
        const auto found = ids.find(id);
        if (found != ids.end()) {
            return found->second;
        }
        const auto index = static_cast<int>(result.Diagram.Participants.size());
        Participant participant;
        participant.Id = id;
        participant.Label = Text::decode(id);
        participant.Line = static_cast<int>(token->getLine());
        result.Diagram.Participants.push_back(std::move(participant));
        ids.emplace(id, index);
        activations.push_back(0);
        ended.push_back(false);
        return index;
    }

    int DiagramBuilder::participantOf(antlr4::ParserRuleContext *actor) {
        const std::string text = actor->getStart()->getText();
        return participant(std::string(Text::trimmed(text)), actor->getStart());
    }

    int DiagramBuilder::usedParticipant(antlr4::ParserRuleContext *actor) {
        const int index = participantOf(actor);
        if (ended[index]) {
            report(Severity::Warning, actor->getStart(),
                   "'" + result.Diagram.Participants[index].Id + "' is used after it was destroyed");
        }
        return index;
    }

    void DiagramBuilder::participantLine(P::ParticipantLineContext *line, bool create) {
        if (auto *c = dynamic_cast<P::ParticipantDeclContext *>(line)) {
            declaration(c->ACTOR()->getSymbol(), ParticipantType::Participant, c->config(), c->alias(), create);
        } else if (auto *c = dynamic_cast<P::ActorDeclContext *>(line)) {
            declaration(c->ACTOR()->getSymbol(), ParticipantType::Actor, c->config(), c->alias(), create);
        } else if (auto *c = dynamic_cast<P::DestroyDeclContext *>(line)) {
            if (create) {
                report(Severity::Error, c->getStart(), "'create' needs 'participant' or 'actor'");
                return;
            }
            const int index = participantOf(c->actor());
            Participant &target = result.Diagram.Participants[index];
            if (target.Destroyed) {
                report(Severity::Error, c->actor()->getStart(), "'" + target.Id + "' is already destroyed");
                return;
            }
            failPendingDestroy();
            target.Destroyed = true;
            pendingDestroy = index;
            destroyPlace = placeOf(c->actor()->getStart());
        }
    }

    void DiagramBuilder::declaration(antlr4::Token *id, ParticipantType type, P::ConfigContext *config,
                                     P::AliasContext *alias, bool create) {
        const std::string name(Text::trimmed(id->getText()));
        if (name.empty()) {
            report(Severity::Error, id, "A participant needs a name");
            return;
        }
        const bool known = ids.count(name) != 0;
        const int index = participant(name, id);
        Participant &target = result.Diagram.Participants[index];

        // A plain `participant A` after `actor A` keeps the figure.
        if (!known || type != ParticipantType::Participant) {
            target.Type = type;
        }
        std::string configAlias;
        if (config != nullptr && config->CONFIG_CONTENT() != nullptr) {
            const std::string content = config->CONFIG_CONTENT()->getText();
            configAlias = configValue(content, "alias");
            const std::string typeName = Text::lower(configValue(content, "type"));
            static const std::pair<const char *, ParticipantType> types[] = {
                {"participant", ParticipantType::Participant}, {"actor", ParticipantType::Actor},
                {"boundary", ParticipantType::Boundary}, {"control", ParticipantType::Control},
                {"entity", ParticipantType::Entity}, {"database", ParticipantType::Database},
                {"collections", ParticipantType::Collections}, {"queue", ParticipantType::Queue}
            };
            bool found = typeName.empty();
            for (const auto &[text, value] : types) {
                if (typeName == text) {
                    target.Type = value;
                    found = true;
                }
            }
            if (!found) {
                report(Severity::Warning, config->getStart(), "Unknown participant type '" + typeName + "'");
            }
        }
        bool wrap = defaultWrap;
        if (alias != nullptr && alias->REST_OF_LINE() != nullptr) {
            const std::string text = label(alias->REST_OF_LINE()->getText(), wrap);
            if (!text.empty()) {
                target.Label = text;
                target.Wrap = wrap;
            }
        } else if (!configAlias.empty()) {
            target.Label = Text::decode(configAlias);
        }

        if (currentBox >= 0) {
            if (target.Box >= 0 && target.Box != currentBox) {
                report(Severity::Error, id, "'" + name + "' can only be in one box");
            } else {
                target.Box = currentBox;
            }
        }
        if (create) {
            if (known) {
                report(Severity::Error, id, "'" + name + "' exists already and cannot be created");
                return;
            }
            failPendingCreate();
            target.Created = true;
            pendingCreate = index;
            createPlace = placeOf(id);
        }
    }

    void DiagramBuilder::failPendingCreate() {
        if (pendingCreate < 0) return;
        Participant &participant = result.Diagram.Participants[pendingCreate];
        participant.Created = false;
        report(Severity::Error, createPlace,
               "The created participant '" + participant.Id + "' needs a following message to it");
        pendingCreate = -1;
    }

    void DiagramBuilder::failPendingDestroy() {
        if (pendingDestroy < 0) return;
        Participant &participant = result.Diagram.Participants[pendingDestroy];
        participant.Destroyed = false;
        report(Severity::Error, destroyPlace,
               "The destroyed participant '" + participant.Id + "' needs a following message from or to it");
        pendingDestroy = -1;
    }

    void DiagramBuilder::activate(int index, int line) {
        ++activations[index];
        Event event;
        event.Kind = EventKind::Activate;
        event.Line = line;
        event.Participant = index;
        result.Diagram.Events.push_back(std::move(event));
    }

    void DiagramBuilder::deactivate(int index, const antlr4::Token *token, int line) {
        if (activations[index] == 0) {
            report(Severity::Error, token,
                   "'" + result.Diagram.Participants[index].Id + "' is not active and cannot be deactivated");
            return;
        }
        --activations[index];
        Event event;
        event.Kind = EventKind::Deactivate;
        event.Line = line;
        event.Participant = index;
        result.Diagram.Events.push_back(std::move(event));
    }

    void DiagramBuilder::message(P::MessageContext *context) {
        Event event;
        event.Kind = EventKind::Message;
        event.Line = static_cast<int>(context->getStart()->getLine());
        Message &message = event.Message;
        message.From = usedParticipant(context->from);
        message.To = usedParticipant(context->to);
        const ArrowStyle style = styleOf(context->arrow()->getStart()->getType());
        message.Style = style.Style;
        message.HeadAtTarget = style.Target;
        message.HeadAtSource = style.Source;
        message.CentralAtSource = context->sourceParens != nullptr;
        message.CentralAtTarget = context->targetParens != nullptr || context->bothParens != nullptr;
        const std::string text = context->TXT()->getText();
        message.Text = label(afterColon(text), message.Wrap);

        if (pendingCreate >= 0) {
            if (message.To == pendingCreate && message.From != pendingCreate) {
                message.Creates = true;
                pendingCreate = -1;
            } else {
                failPendingCreate();
            }
        }
        if (pendingDestroy >= 0) {
            if (message.To == pendingDestroy || message.From == pendingDestroy) {
                message.Destroys.push_back(pendingDestroy);
                ended[pendingDestroy] = true;
                activations[pendingDestroy] = 0;
                pendingDestroy = -1;
            } else {
                failPendingDestroy();
            }
        }
        if (numbering) {
            message.Number = formatNumber(number);
        }
        number = std::min(number + step, LargestNumber);

        const int from = message.From;
        const int to = message.To;
        const int line = event.Line;
        result.Diagram.Events.push_back(std::move(event));
        if (context->PLUS() != nullptr) {
            activate(to, line);
        } else if (context->MINUS() != nullptr) {
            deactivate(from, context->MINUS()->getSymbol(), line);
        }
    }

    void DiagramBuilder::note(P::NoteContext *context) {
        Event event;
        event.Kind = EventKind::Note;
        event.Line = static_cast<int>(context->getStart()->getLine());
        Note &note = event.Note;
        note.Position = context->LEFT_OF() != nullptr ? NotePosition::LeftOf
                        : context->RIGHT_OF() != nullptr ? NotePosition::RightOf : NotePosition::Over;
        note.First = usedParticipant(context->actor(0));
        if (context->actor().size() > 1) {
            const int second = usedParticipant(context->actor(1));
            note.Second = second == note.First ? -1 : second;
        }
        const std::string text = context->TXT()->getText();
        note.Text = label(afterColon(text), note.Wrap);
        result.Diagram.Events.push_back(std::move(event));
    }

    void DiagramBuilder::autonumber(P::AutonumberContext *context) {
        if (context->OFF() != nullptr) {
            numbering = false;
            return;
        }
        numbering = true;
        const auto numbers = context->NUM();
        if (!numbers.empty()) {
            number = hundredths(numbers[0]->getText());
            step = numbers.size() > 1 ? hundredths(numbers[1]->getText()) : 100;
        }
    }

    void DiagramBuilder::menu(P::MenuContext *context) {
        const int index = participantOf(context->actor());
        Participant &target = result.Diagram.Participants[index];
        const std::string token = context->TXT()->getText();
        const std::string_view value = Text::trimmed(afterColon(token));
        std::map<std::string, std::string> entries;
        if (context->LINK() != nullptr) {
            const std::size_t at = value.find('@');
            if (at == std::string_view::npos) {
                report(Severity::Warning, context->TXT()->getSymbol(), "A link is written as 'label @ url'");
                return;
            }
            target.Links.push_back({Text::decode(value.substr(0, at)), std::string(Text::trimmed(value.substr(at + 1)))});
        } else if (context->DETAILS() != nullptr) {
            target.Details = std::string(value);
        } else if (!Text::readObject(value, entries)) {
            report(Severity::Warning, context->TXT()->getSymbol(), "A JSON object is expected here");
        } else if (context->LINKS() != nullptr) {
            for (const auto &[name, url] : entries) {
                target.Links.push_back({name, url});
            }
        } else {
            for (const auto &[name, property] : entries) {
                target.Properties[name] = property;
            }
        }
    }

    void DiagramBuilder::box(P::BoxItemContext *context) {
        const bool nested = std::any_of(open.begin(), open.end(), [](const OpenBlock &block) { return block.IsBox; });
        if (nested || ignoredBlocks > 0 || open.size() >= MaximumBlockDepth) {
            report(Severity::Error, context->getStart(), nested ? "Boxes cannot be nested" : "Blocks are nested too deeply");
            ++ignoredBlocks;
            return;
        }
        Box box;
        if (context->REST_OF_LINE() != nullptr) {
            const std::string text = context->REST_OF_LINE()->getText();
            bool wrap = defaultWrap;
            const std::string_view rest = Text::takeWrapPrefix(text, wrap);
            const std::string start = Text::lower(rest.substr(0, 5));
            std::size_t colorEnd = 0;
            if (start.rfind("rgb(", 0) == 0 || start.rfind("rgba(", 0) == 0 || start.rfind("hsl(", 0) == 0
                || start.rfind("hsla(", 0) == 0) {
                const std::size_t close = rest.find(')');
                colorEnd = close == std::string_view::npos ? rest.size() : close + 1;
                box.Color = std::string(rest.substr(0, colorEnd));
                if (!parseCssColor(box.Color)) {
                    report(Severity::Warning, context->REST_OF_LINE()->getSymbol(), "Unsupported color");
                }
            } else {
                const std::size_t space = std::min(rest.find_first_of(" \t"), rest.size());
                if (parseCssColor(rest.substr(0, space))) {
                    colorEnd = space;
                    box.Color = std::string(rest.substr(0, space));
                }
            }
            box.Label = Text::decode(rest.substr(colorEnd));
        }
        currentBox = static_cast<int>(result.Diagram.Boxes.size());
        result.Diagram.Boxes.push_back(std::move(box));
        open.push_back({true, BlockKind::Loop, placeOf(context->getStart())});
    }

    void DiagramBuilder::block(P::BlockItemContext *context) {
        BlockKind kind = BlockKind::Loop;
        switch (context->blockKeyword()->getStart()->getType()) {
            case P::OPT: kind = BlockKind::Opt; break;
            case P::BREAK: kind = BlockKind::Break; break;
            case P::ALT: kind = BlockKind::Alt; break;
            case P::PAR: kind = BlockKind::Par; break;
            case P::PAR_OVER: kind = BlockKind::ParOver; break;
            case P::CRITICAL: kind = BlockKind::Critical; break;
            case P::RECT: kind = BlockKind::Rect; break;
            default: break;
        }
        if (ignoredBlocks > 0 || open.size() >= MaximumBlockDepth) {
            if (ignoredBlocks == 0) {
                report(Severity::Error, context->getStart(), "Blocks are nested too deeply");
            }
            ++ignoredBlocks;
            return;
        }
        Event event;
        event.Kind = EventKind::BlockStart;
        event.Line = static_cast<int>(context->getStart()->getLine());
        event.Block = kind;
        if (context->REST_OF_LINE() != nullptr) {
            const std::string text = context->REST_OF_LINE()->getText();
            if (kind == BlockKind::Rect) {
                event.Color = std::string(Text::trimmed(text));
            } else {
                event.Label = label(text, event.Wrap);
            }
        }
        if (kind == BlockKind::Rect && !parseCssColor(event.Color)) {
            report(Severity::Warning, context->getStart(), "'rect' has no valid color");
        }
        result.Diagram.Events.push_back(std::move(event));
        open.push_back({false, kind, placeOf(context->getStart())});
    }

    void DiagramBuilder::section(P::SectionItemContext *context) {
        if (ignoredBlocks > 0) return;
        const std::size_t type = context->sectionKeyword()->getStart()->getType();
        const bool inBlock = !open.empty() && !open.back().IsBox;
        const BlockKind kind = inBlock ? open.back().Kind : BlockKind::Loop;
        const bool fits = inBlock && ((type == P::ELSE && kind == BlockKind::Alt)
                || (type == P::AND && (kind == BlockKind::Par || kind == BlockKind::ParOver))
                || (type == P::OPTION && kind == BlockKind::Critical));
        if (!fits) {
            report(Severity::Error, context->getStart(),
                   type == P::ELSE ? "'else' is only allowed inside 'alt'"
                   : type == P::AND ? "'and' is only allowed inside 'par'"
                                    : "'option' is only allowed inside 'critical'");
            return;
        }
        Event event;
        event.Kind = EventKind::BlockSection;
        event.Line = static_cast<int>(context->getStart()->getLine());
        event.Block = kind;
        if (context->REST_OF_LINE() != nullptr) {
            event.Label = label(context->REST_OF_LINE()->getText(), event.Wrap);
        }
        result.Diagram.Events.push_back(std::move(event));
    }

    void DiagramBuilder::end(antlr4::Token *token) {
        if (ignoredBlocks > 0) {
            --ignoredBlocks;
            return;
        }
        if (open.empty()) {
            report(Severity::Error, token, "'end' without an open block");
            return;
        }
        if (open.back().IsBox) {
            currentBox = -1;
        } else {
            Event event;
            event.Kind = EventKind::BlockEnd;
            event.Line = static_cast<int>(token->getLine());
            event.Block = open.back().Kind;
            result.Diagram.Events.push_back(std::move(event));
        }
        open.pop_back();
    }

    void DiagramBuilder::title(antlr4::Token *token) {
        const std::string text = token->getText();
        // "title x" or "title: x"
        std::string_view value = std::string_view(text).substr(5);
        if (token->getType() == P::LEGACY_TITLE) {
            value.remove_prefix(1);
        }
        result.Diagram.Title = Text::decode(value);
    }

    void DiagramBuilder::finish() {
        failPendingCreate();
        failPendingDestroy();
        while (!open.empty()) {
            const OpenBlock &block = open.back();
            report(Severity::Error, block.Start,
                   std::string("'") + (block.IsBox ? "box" : keywordOf(block.Kind)) + "' has no matching 'end'");
            if (!block.IsBox) {
                Event event;
                event.Kind = EventKind::BlockEnd;
                event.Line = block.Start.Line;
                event.Block = block.Kind;
                result.Diagram.Events.push_back(std::move(event));
            }
            open.pop_back();
        }
        currentBox = -1;
    }
}
