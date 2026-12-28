/**
 * Layered ("Sugiyama style") layout of a directed graph with nested clusters. It knows nothing about diagrams: class
 * and state diagrams use it, flowcharts can.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_GRAPHLAYOUT_H
#define STRUCTURASYSTEMS_MERMAID_GRAPHLAYOUT_H

#include "mermaid/Geometry.h"

#include <vector>

namespace StructuraSystems::Mermaid {
    struct GraphNode {
        Size Box{};
        int Cluster = -1;          ///< Index in Graph::Clusters, -1 outside all.
        /**
         * Room that is kept free beside the node for things of the caller (notes). Across the direction of the graph:
         * left and right for TopToBottom and BottomToTop, above and below otherwise. No edge passes through it.
         */
        double Before = 0;
        double After = 0;
        /** Edges end in the middle of a side only (diamonds, circles). */
        bool CenterPorts = false;
    };

    struct GraphCluster {
        int Parent = -1;  ///< Index in Graph::Clusters.
        Size Title{};     ///< Room for the title at the top of the cluster.
    };

    struct GraphEdge {
        int From = 0;  ///< Index in Graph::Nodes.
        int To = 0;
        Size Label{};      ///< Middle label, empty without.
        Size FromLabel{};  ///< Small text beside the end at From (multiplicities).
        Size ToLabel{};
        /** The least number of layers between the ends; 1 for neighbouring layers. At most 16. */
        int Length = 1;
    };

    struct Graph {
        std::vector<GraphNode> Nodes;
        std::vector<GraphCluster> Clusters;
        std::vector<GraphEdge> Edges;
        Direction Flow = Direction::TopToBottom;
    };

    struct GraphOptions {
        double NodeGap = 36;         ///< Between neighbours of one layer.
        double LayerGap = 30;        ///< Between layers (on top of the straight ends of the edges).
        double Stub = 14;            ///< Shortest straight piece of an edge at a node.
        double ClusterPadding = 16;
        double ComponentGap = 40;
        double Margin = 8;
        /** Clusters nested deeper are dissolved into the one above. */
        int MaximumClusterDepth = 64;
        /** Long edges beyond this many helper points are led around the graph instead. */
        int MaximumDummies = 20000;
        double LoopStep = 18;   ///< How far each further edge from a node to itself reaches out.
        double LoopSpread = 12; ///< Half the distance between the ends of such an edge, about.
        /** If set, the ends of further such edges are this far apart, and the node grows to make room for them. */
        double LoopPitch = 0;
    };

    struct GraphRoute {
        std::vector<Point> Points;  ///< From the border of From to the border of To.
        Rect Label;                 ///< Empty without label.
        Rect FromLabel;
        Rect ToLabel;
    };

    struct GraphGeometry {
        double Width = 0;
        double Height = 0;
        /** Per node. A node may be made larger than asked for, so that the texts at its edges fit. */
        std::vector<Rect> Nodes;
        std::vector<Rect> Clusters;       ///< Per cluster; empty for dissolved ones.
        std::vector<Rect> ClusterTitles;  ///< Per cluster.
        std::vector<GraphRoute> Edges;    ///< Per edge; without points if an end is no node.
    };

    /**
     * Places the nodes in layers along the direction of the graph. Deterministic; never fails: edges and clusters that
     * refer to nothing are ignored.
     *
     * Nodes do not overlap each other, labels or clusters they do not belong to, clusters contain their nodes and
     * sub-clusters, and edges do not run through nodes.
     */
    GraphGeometry layoutGraph(const Graph &graph, const GraphOptions &options = GraphOptions());
}

#endif //STRUCTURASYSTEMS_MERMAID_GRAPHLAYOUT_H
