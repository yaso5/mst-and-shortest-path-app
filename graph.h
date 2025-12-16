#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

/* ============================================================
   Edge
   Represents a weighted undirected edge in the graph
   ============================================================ */
struct Edge
{
    int u;   // Start vertex index
    int v;   // End vertex index
    int w;   // Edge weight
};

/* ============================================================
   Graph
   Pure data / algorithm class (NO GUI)
   Used for:
     - Loading graph data from file
     - Computing Minimum Spanning Tree using Kruskal
   ============================================================ */
class Graph
{
public:
    int n = 0;                     // Number of nodes
    std::vector<Edge> edges;       // Edge list

    // Load graph from text file
    bool loadFromFile(const char* filename);

    // Compute MST using Kruskal's algorithm
    std::vector<Edge> kruskalMST() const;
};

#endif // GRAPH_H
