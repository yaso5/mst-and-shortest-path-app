#include "glgraph.h"

/* ===================== Qt Includes ===================== */
#include <QPainter>
#include <QFile>
#include <QTextStream>
#include <QMatrix4x4>
#include <QtMath>

/* ===================== OpenGL / Qt OpenGL ===================== */
#include <QtOpenGL>
#include <QOpenGLFunctions>
#include <GL/glu.h>

/* ===================== STL / Math ===================== */
#include <algorithm>
#include <cmath>

/* ===================== Rendering Constants ===================== */
static constexpr float NODE_SIZE = 0.07f;
static constexpr float NODE_SIZE_SELECTED = 0.1f;

/* ============================================================
   Forward declaration:
   Projects nodes to screen space and returns nearest node index
   ============================================================ */
static int pickNode(
    const std::vector<QVector3D>& nodes,
    int w,
    int h,
    const QPoint& mouse,
    float rotX,
    float rotY,
    float zoom
);

/* ============================================================
   Constructor
   ============================================================ */
GLGraph::GLGraph(QWidget* parent)
    : QOpenGLWidget(parent)
{
}

/* ============================================================
   OpenGL initialization
   ============================================================ */
void GLGraph::initializeGL()
{
    glEnable(GL_DEPTH_TEST);
    glPointSize(10.0f);

    // Dark background color
    glClearColor(0.08f, 0.08f, 0.1f, 1.0f);

    // Smooth edges
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    // Alpha blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

/* ============================================================
   Compute geometric center of the graph
   ============================================================ */
QVector3D GLGraph::graphCenter() const
{
    if (nodes.empty())
        return QVector3D(0, 0, 0);

    QVector3D c(0, 0, 0);
    for (const auto& n : nodes)
        c += n;

    return c / nodes.size();
}

/* ============================================================
   Handle OpenGL resize (update projection matrix)
   ============================================================ */
void GLGraph::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);

    projection.setToIdentity();
    projection.perspective(
        45.0f,
        float(w) / float(h > 0 ? h : 1),
        0.1f,
        100.0f
    );
}

/* ============================================================
   Load graph from file
   ============================================================ */
bool GLGraph::loadFromFile(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);

    int n, m;
    in >> n >> m;

    nodes.clear();
    edges.clear();
    mst.clear();

    // Arrange nodes in a circle (XY plane)
    for (int i = 0; i < n; ++i)
    {
        float angle = (2.0f * M_PI * i) / n;
        nodes.push_back(QVector3D(
            std::cos(angle) * 2.0f,
            std::sin(angle) * 2.0f,
            0.0f
        ));
    }

    // Read edges
    for (int i = 0; i < m; ++i)
    {
        Edge e;
        in >> e.u >> e.v >> e.w;
        edges.push_back(e);
    }

    update();
    return true;
}

/* ============================================================
   Center graph around origin
   ============================================================ */
void GLGraph::centerGraph()
{
    if (nodes.empty())
        return;

    QVector3D center(0, 0, 0);
    for (const auto& n : nodes)
        center += n;

    center /= float(nodes.size());

    for (auto& n : nodes)
        n -= center;
}

/* ============================================================
   Clear graph data
   ============================================================ */
void GLGraph::clearGraph()
{
    nodes.clear();
    edges.clear();
    mst.clear();
    update();
}

/* ============================================================
   Compute Minimum Spanning Tree (Kruskal)
   ============================================================ */
void GLGraph::showMST()
{
    mst.clear();
    if (nodes.empty())
        return;

    std::vector<int> parent(nodes.size());
    for (int i = 0; i < parent.size(); ++i)
        parent[i] = i;

    auto findRoot = [&](int x)
        {
            while (parent[x] != x)
                x = parent[x];
            return x;
        };

    std::vector<Edge> sorted = edges;
    std::sort(
        sorted.begin(),
        sorted.end(),
        [](const Edge& a, const Edge& b)
        {
            return a.w < b.w;
        }
    );

    for (const auto& e : sorted)
    {
        int a = findRoot(e.u);
        int b = findRoot(e.v);
        if (a != b)
        {
            parent[a] = b;
            mst.push_back(e);
        }
    }

    update();
}

/* ============================================================
   Render scene
   ============================================================ */
void GLGraph::paintGL()
{
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /* ---------- Projection ---------- */
    QMatrix4x4 projection;
    projection.perspective(
        45.0f,
        float(width()) / float(height()),
        0.1f,
        100.0f
    );

    /* ---------- View ---------- */
    QMatrix4x4 view;
    view.translate(0, 0, zoom);
    view.rotate(rotX, 1, 0, 0);
    view.rotate(rotY, 0, 1, 0);

    QMatrix4x4 mvp = projection * view;

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(mvp.constData());

    /* ---------- Draw edges ---------- */
    glLineWidth(2.5f);
    glColor4f(0.75f, 0.75f, 0.75f, 0.7f);

    glBegin(GL_LINES);
    for (const auto& e : edges)
    {
        glVertex3f(nodes[e.u].x(), nodes[e.u].y(), nodes[e.u].z());
        glVertex3f(nodes[e.v].x(), nodes[e.v].y(), nodes[e.v].z());
    }
    glEnd();

    /* ---------- Draw MST ---------- */
    glLineWidth(4.0f);
    glColor3f(1.0f, 0.75f, 0.2f);

    glBegin(GL_LINES);
    for (const auto& e : mst)
    {
        glVertex3f(nodes[e.u].x(), nodes[e.u].y(), nodes[e.u].z());
        glVertex3f(nodes[e.v].x(), nodes[e.v].y(), nodes[e.v].z());
    }
    glEnd();

    /* ---------- Draw shortest path ---------- */
    glLineWidth(5.5f);
    glColor3f(0.0f, 1.0f, 0.3f);

    glBegin(GL_LINES);
    for (const Edge& e : shortestPath)
    {
        if (e.u < 0 || e.v < 0 ||
            e.u >= (int)nodes.size() ||
            e.v >= (int)nodes.size())
            continue;

        glVertex3f(nodes[e.u].x(), nodes[e.u].y(), nodes[e.u].z());
        glVertex3f(nodes[e.v].x(), nodes[e.v].y(), nodes[e.v].z());
    }
    glEnd();

    glLineWidth(1.0f);

    /* ---------- Draw nodes ---------- */
    glPointSize(10.0f);
    glColor3f(0, 0, 1);

    glBegin(GL_POINTS);
    for (const auto& n : nodes)
        glVertex3f(n.x(), n.y(), n.z());
    glEnd();

    /* ---------- Node labels ---------- */
    QPainter painter(this);
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 10, QFont::Bold));

    for (int i = 0; i < nodes.size(); ++i)
    {
        QVector4D clip = mvp * QVector4D(nodes[i], 1.0f);
        if (clip.w() <= 0) continue;

        QPoint screen(
            (clip.x() / clip.w() * 0.5f + 0.5f) * width(),
            (-clip.y() / clip.w() * 0.5f + 0.5f) * height()
        );

        painter.drawText(screen + QPoint(6, -6), QString::number(i));
    }
    painter.end();

    /* ---------- Shortest path info ---------- */
    if (!shortestPath.empty())
    {
        QPainter p(this);
        p.setPen(Qt::darkGreen);
        p.setFont(QFont("Arial", 11, QFont::Bold));
        p.drawText(
            10,
            height() - 10,
            QString("Shortest Path: %1 → %2 | Cost = %3")
            .arg(startNode)
            .arg(endNode)
            .arg(shortestPathCost)
        );
        p.end();
    }
}

/* ============================================================
   Mouse move handler
   ============================================================ */
void GLGraph::mouseMoveEvent(QMouseEvent* event)
{
    QPoint delta = event->pos() - lastMouse;

    if (draggingNode && selectedNode >= 0)
    {
        // Camera-relative node dragging
        float dx = delta.x() * 0.01f;
        float dy = -delta.y() * 0.01f;

        float rad = qDegreesToRadians(rotY);
        float cosY = std::cos(rad);
        float sinY = std::sin(rad);

        QVector3D move(
            dx * cosY,
            dy,
            dx * sinY
        );

        nodes[selectedNode] += move;
        update();
    }
    else
    {
        // Scene rotation
        rotX += delta.y();
        rotY += delta.x();
        update();
    }

    lastMouse = event->pos();
}

/* ============================================================
   Mouse release handler
   ============================================================ */
void GLGraph::mouseReleaseEvent(QMouseEvent*)
{
    draggingNode = false;
    selectedNode = -1;
}


/* ============================================================
   Mouse press handler
   Handles node dragging and start/end selection
   ============================================================ */
void GLGraph::mousePressEvent(QMouseEvent* event)
{
    lastMouse = event->pos();

    // ===============================
    // DRAGGING MODE (SHIFT + LEFT CLICK)
    // ===============================
    if ((event->modifiers() & Qt::ShiftModifier) &&
        event->button() == Qt::LeftButton)
    {
        int picked = pickNode(
            nodes,
            width(),
            height(),
            event->pos(),
            rotX,
            rotY,
            zoom
        );

        if (picked != -1)
        {
            selectedNode = picked;
            draggingNode = true;
        }
        return;
    }

    // ===============================
    // NODE SELECTION MODE
    // Left  click → start node
    // Right click → end node
    // ===============================
    int picked = pickNode(
        nodes,
        width(),
        height(),
        event->pos(),
        rotX,
        rotY,
        zoom
    );

    if (picked != -1)
    {
        if (event->button() == Qt::LeftButton)
        {
            startNode = picked;
        }
        else if (event->button() == Qt::RightButton)
        {
            endNode = picked;
        }
    }

    // Automatically compute shortest path when both ends are selected
    if (startNode >= 0 && endNode >= 0)
        showShortestPath(startNode, endNode);
}

/* ============================================================
   Mouse wheel handler (zoom control)
   ============================================================ */
void GLGraph::wheelEvent(QWheelEvent* event)
{
    zoom += event->angleDelta().y() / 120.0f;
    update();
}

/* ============================================================
   Compute shortest path (Dijkstra)
   ============================================================ */
void GLGraph::showShortestPath(int start, int end)
{
    shortestPath.clear();
    shortestPathCost = 0.0f;

    int n = nodes.size();
    if (n == 0) return;
    if (start < 0 || end < 0 || start >= n || end >= n) return;

    const float INF = 1e9f;

    std::vector<float> dist(n, INF);
    std::vector<int>   prev(n, -1);
    std::vector<bool>  used(n, false);

    dist[start] = 0.0f;

    for (int i = 0; i < n; ++i)
    {
        int   u = -1;
        float best = INF;

        for (int j = 0; j < n; ++j)
        {
            if (!used[j] && dist[j] < best)
            {
                best = dist[j];
                u = j;
            }
        }

        if (u == -1) break;
        used[u] = true;

        for (const Edge& e : edges)
        {
            int v = -1;
            if (e.u == u) v = e.v;
            else if (e.v == u) v = e.u;
            else continue;

            if (dist[u] + e.w < dist[v])
            {
                dist[v] = dist[u] + e.w;
                prev[v] = u;
            }
        }
    }

    // 🔴 No path exists
    if (prev[end] == -1)
    {
        update();
        return;
    }

    // Build path as edges (reverse traversal)
    for (int v = end; prev[v] != -1; v = prev[v])
    {
        int u = prev[v];
        shortestPath.push_back({ u, v, 0.0f });
    }

    shortestPathCost = dist[end];
    update();
}

/* ============================================================
   Node picking helper
   Projects nodes to screen space and finds closest one
   ============================================================ */
static int pickNode(
    const std::vector<QVector3D>& nodes,
    int w,
    int h,
    const QPoint& mouse,
    float rotX,
    float rotY,
    float zoom
)
{
    if (nodes.empty())
        return -1;

    QMatrix4x4 proj;
    proj.perspective(
        45.0f,
        float(w) / float(h),
        0.1f,
        100.0f
    );

    QMatrix4x4 view;
    view.translate(0, 0, zoom);
    view.rotate(rotX, 1, 0, 0);
    view.rotate(rotY, 0, 1, 0);

    int   best = -1;
    float bestDist = 15.0f;

    for (int i = 0; i < (int)nodes.size(); ++i)
    {
        QVector4D clip = proj * view * QVector4D(nodes[i], 1.0f);
        if (clip.w() <= 0.0f)
            continue;

        QVector3D ndc = clip.toVector3DAffine();

        QPoint screen(
            int((ndc.x() * 0.5f + 0.5f) * w),
            int((1.0f - (ndc.y() * 0.5f + 0.5f)) * h)
        );

        float d = (screen - mouse).manhattanLength();
        if (d < bestDist)
        {
            bestDist = d;
            best = i;
        }
    }

    return best;
}

/* ============================================================
   Export MST to file
   ============================================================ */
#include <QFile>
#include <QTextStream>

bool GLGraph::exportMST(const QString& filePath) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    out << "=== Minimum Spanning Tree ===\n";

    if (mst.empty())
    {
        out << "MST not computed\n";
        return true;
    }

    float totalCost = 0.0f;
    for (const Edge& e : mst)
    {
        out << e.u << " -- " << e.v << " (w=" << e.w << ")\n";
        totalCost += e.w;
    }

    out << "Total MST Cost = " << totalCost << "\n";
    return true;
}

/* ============================================================
   Export shortest path to file
   ============================================================ */
bool GLGraph::exportShortestPath(const QString& filePath) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    out << "=== Shortest Path ===\n";

    if (shortestPath.empty() || startNode == -1 || endNode == -1)
    {
        out << "Shortest path not computed\n";
        return true;
    }

    out << "Start Node = " << startNode << "\n";
    out << "End Node   = " << endNode << "\n\n";

    float totalCost = 0.0f;
    for (const Edge& e : shortestPath)
    {
        out << e.u << " -> " << e.v << " (w=" << e.w << ")\n";
        totalCost += e.w;
    }

    out << "\nTotal Path Cost = " << totalCost << "\n";
    return true;
}
