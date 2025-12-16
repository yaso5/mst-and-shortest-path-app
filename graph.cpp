#include "graph.h"
#include <fstream>
#include <algorithm>

/* ============================================================
   Load graph from file
   File format:
     n m
     u v w   (m lines)
   ============================================================ */
bool Graph::loadFromFile(const char* filename)
{
    std::ifstream in(filename);
    if (!in)
        return false;

    int m;
    in >> n >> m;

    edges.clear();

    // Read all edges
    for (int i = 0; i < m; ++i)
    {
        Edge e;
        in >> e.u >> e.v >> e.w;
        edges.push_back(e);
    }

    return true;
}

/* ============================================================
   Disjoint Set (Union-Find)
   Finds representative of set containing x
   Uses path compression
   ============================================================ */
static int findSet(int x, std::vector<int>& p)
{
    if (p[x] == x)
        return x;

    return p[x] = findSet(p[x], p);
}

/* ============================================================
   Kruskal's Algorithm
   Computes Minimum Spanning Tree (MST)
   ============================================================ */
std::vector<Edge> Graph::kruskalMST() const
{
    std::vector<Edge> result;          // MST edges
    std::vector<Edge> sorted = edges;  // Sorted copy of edges
    std::vector<int>  parent(n);       // Disjoint-set parents

    // Initialize disjoint sets
    for (int i = 0; i < n; ++i)
        parent[i] = i;

    // Sort edges by weight
    std::sort(
        sorted.begin(),
        sorted.end(),
        [](const Edge& a, const Edge& b)
        {
            return a.w < b.w;
        }
    );

    // Kruskal main loop
    for (const Edge& e : sorted)
    {
        int a = findSet(e.u, parent);
        int b = findSet(e.v, parent);

        if (a != b)
        {
            result.push_back(e);
            parent[a] = b; // Union
        }
    }

    return result;
}
