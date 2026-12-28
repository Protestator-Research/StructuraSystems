/**
 * Layout of an entity relationship diagram. The entities, relationships and subgraphs are placed like the nodes,
 * links and subgraphs of a flowchart; an entity is a header above the table of its attributes.
 */

#include "DiagramLayoutSupport.h"
#include "TextBlocks.h"

#include "mermaid/Parser.h"

#include <algorithm>

namespace StructuraSystems::Mermaid {
    namespace {
        constexpr int Columns = 4;
        constexpr double CellPadding = 7;    ///< Left and right of the text of a cell.
        constexpr double RowPadding = 4;     ///< Above and below it.
        constexpr double HeaderPadding = 8;
        constexpr double MinimumWidth = 100;
        constexpr double MinimumHeight = 44;  ///< Room for the ends of two relationships on one side.

        /** Widest text of each column before it is wrapped. */
        constexpr double ColumnWrap[Columns] = {180, 180, 60, 220};

        std::size_t at(int index) { return static_cast<std::size_t>(index); }

        /** An entity with its texts placed relative to its upper left corner, and the size it needs. */
        struct Table {
            ErEntityLayout Entity;
            double Width = 0;
            double Height = 0;
            double Header = 0;
            double ColumnWidth[Columns] = {};
        };

        Table tableOf(const ErEntity &entity, const TextMeasurer &measurer, const LayoutOptions &options) {
            Table table;
            table.Entity.Name = TextBlocks(measurer, options.WrapWidth).block(entity.Label, TextRole::Heading, true);
            table.Header = std::max(table.Entity.Name.Bounds.Height + 2 * HeaderPadding, 30.0);
            const std::size_t rows = std::min(entity.Attributes.size(), static_cast<std::size_t>(MaximumMembers));
            for (std::size_t r = 0; r < rows; ++r) {
                const ErAttribute &attribute = entity.Attributes[r];
                const std::string *texts[Columns] = {&attribute.Type, &attribute.Name, &attribute.Keys,
                                                     &attribute.Comment};
                ErRowLayout row;
                for (int c = 0; c < Columns; ++c) {
                    if (texts[c]->empty()) continue;
                    row.Cells[c] = TextBlocks(measurer, ColumnWrap[c]).block(*texts[c], TextRole::Message, c != 2);
                    table.ColumnWidth[c] = std::max(table.ColumnWidth[c], row.Cells[c].Bounds.Width + 2 * CellPadding);
                }
                table.Entity.Rows.push_back(std::move(row));
            }
            double columns = 0;
            for (const double width : table.ColumnWidth) columns += width;
            table.Width = std::max({MinimumWidth, columns, table.Entity.Name.Bounds.Width + 2 * 12});
            table.Height = table.Header;
            for (ErRowLayout &row : table.Entity.Rows) {
                double height = 14;
                for (const TextBlock &cell : row.Cells) height = std::max(height, cell.Bounds.Height);
                row.Bounds = {0, table.Height, table.Width, height + 2 * RowPadding};
                table.Height += row.Bounds.Height;
            }
            if (table.Entity.Rows.empty()) table.Height = std::max(table.Height, MinimumHeight);
            return table;
        }

        /** Puts the texts of the table into the box the graph layout gave it, which may be wider. */
        ErEntityLayout place(Table &&table, const Rect &bounds) {
            ErEntityLayout entity = std::move(table.Entity);
            entity.Bounds = bounds;
            const double header = entity.Rows.empty() ? bounds.Height : table.Header;
            TextBlocks::move(entity.Name, bounds.centerX() - entity.Name.Bounds.Width / 2,
                             bounds.Y + (header - entity.Name.Bounds.Height) / 2);
            if (entity.Rows.empty()) return entity;
            double columns = 0;
            int used = 0;
            for (const double width : table.ColumnWidth) {
                columns += width;
                if (width > 0) ++used;
            }
            // Additional room is shared by the columns.
            const double extra = used > 0 ? std::max(0.0, bounds.Width - columns) / used : 0;
            double left[Columns];
            double x = bounds.X;
            for (int c = 0; c < Columns; ++c) {
                left[c] = x;
                if (table.ColumnWidth[c] <= 0) continue;
                if (x > bounds.X) entity.Columns.push_back(x);
                x += table.ColumnWidth[c] + extra;
            }
            for (ErRowLayout &row : entity.Rows) {
                row.Bounds = {bounds.X, bounds.Y + row.Bounds.Y, bounds.Width, row.Bounds.Height};
                for (int c = 0; c < Columns; ++c) {
                    if (row.Cells[c].Lines.empty()) continue;
                    TextBlocks::move(row.Cells[c], left[c] + CellPadding, row.Bounds.Y + RowPadding);
                }
            }
            return entity;
        }
    }

    ErLayout layoutErDiagram(const ErDiagram &diagram, const TextMeasurer &measurer, const LayoutOptions &options) {
        std::vector<Table> tables;
        tables.reserve(diagram.Entities.size());
        FlowDiagram graph;
        graph.Title = diagram.Title;
        graph.Flow = diagram.Flow;
        graph.Subgraphs = diagram.Subgraphs;
        graph.StyleDefinitions = diagram.StyleDefinitions;
        for (const ErEntity &entity : diagram.Entities) {
            tables.push_back(tableOf(entity, measurer, options));
            FlowNode node;
            node.Id = entity.Id;
            node.Subgraph = entity.Subgraph;
            node.StyleClasses = entity.StyleClasses;
            node.Styles = entity.Styles;
            graph.Nodes.push_back(std::move(node));
        }
        for (const ErRelationship &relationship : diagram.Relationships) {
            FlowLink link;
            link.From = relationship.From;
            link.To = relationship.To;
            link.Label = relationship.Label;
            graph.Links.push_back(std::move(link));
        }

        FlowAdjustments adjustments;
        adjustments.NodeSize = [&tables](int node) {
            return Size{tables[at(node)].Width, tables[at(node)].Height};
        };
        adjustments.LinkEnd = {16, ErMarkerLength};
        adjustments.Options.NodeGap = 44;
        adjustments.Options.LayerGap = 40;
        adjustments.Options.Stub = ErMarkerLength + 10;
        adjustments.Options.LoopStep = ErMarkerLength + 12;
        adjustments.Options.LoopSpread = 9;
        adjustments.Options.LoopPitch = 16;
        adjustments.LoopLabelsBeside = true;
        FlowLayout placed = layoutFlowGraph(graph, measurer, options, adjustments);

        ErLayout result;
        result.Width = placed.Width;
        result.Height = placed.Height;
        result.Title = std::move(placed.Title);
        result.Subgraphs = std::move(placed.Subgraphs);
        for (const FlowNodeLayout &node : placed.Nodes) {
            ErEntityLayout entity = place(std::move(tables[at(node.Node)]), node.Bounds);
            entity.Entity = node.Node;
            entity.Style = node.Style;
            result.Entities.push_back(std::move(entity));
        }
        for (std::size_t i = 0; i < diagram.Relationships.size(); ++i) {
            const ErRelationship &source = diagram.Relationships[i];
            ErRelationshipLayout relationship;
            relationship.Identifying = source.Identifying;
            relationship.FromCardinality = source.FromCardinality;
            relationship.ToCardinality = source.ToCardinality;
            relationship.Points = std::move(placed.Links[i].Points);
            relationship.Label = std::move(placed.Links[i].Label);
            result.Relationships.push_back(std::move(relationship));
        }
        return result;
    }
}
