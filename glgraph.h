#pragma once

#include <QOpenGLWidget>
#include <QVector3D>
#include <QMouseEvent>
#include <QMatrix4x4>
#include <vector>

/* ============================================================
   Edge structure
   Represents a weighted undirected edge (u -- v)
   ============================================================ */
struct Edge
{
    int   u;   // Start node index
    int   v;   // End node index
    float w;   // Edge weight
};

/* ============================================================
   GLGraph
   OpenGL-based interactive graph visualizer
   Supports:
     - Graph loading
     - MST visualization
     - Shortest path visualization
     - Mouse interaction (rotate, zoom, drag nodes)
   ============================================================ */
class GLGraph : public QOpenGLWidget
{
    Q_OBJECT

public:
    explicit GLGraph(QWidget* parent = nullptr);

    // ===== Graph info =====
    int  getNodeCount() const { return nodes.size(); }
    int  getStartNode() const { return startNode; }
    int  getEndNode()   const { return endNode; }

    // ===== Graph operations =====
    bool loadFromFile(const QString& path);
    void clearGraph();
    void showMST();
    void showShortestPath(int start, int end);
    void centerGraph();

    // ===== Export =====
    bool exportMST(const QString& filePath) const;
    bool exportShortestPath(const QString& filePath) const;

    // ===== Utilities =====
    QVector3D graphCenter() const;

protected:
    // ===== OpenGL lifecycle =====
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

    // ===== Mouse events =====
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    // ===== Graph data =====
    std::vector<QVector3D> nodes;        // Node positions
    std::vector<Edge>     edges;        // All graph edges
    std::vector<Edge>     mst;           // Minimum spanning tree
    std::vector<Edge>     shortestPath; // Shortest path edges

    int   startNode = -1;                // Selected start node
    int   endNode = -1;                // Selected end node

    // ===== Interaction state =====
    bool draggingNode = false;
    int  selectedNode = -1;
    QPoint lastMouse;

    // ===== Camera / view control =====
    QMatrix4x4 projection;
    float rotX = 20.0f;
    float rotY = -30.0f;
    float zoom = -8.0f;

    // ===== Path cost =====
    float shortestPathCost = 0.0f;
};
