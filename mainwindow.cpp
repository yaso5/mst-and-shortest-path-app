#include "mainwindow.h"
#include "glgraph.h"

#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QDebug>

/*
 * MainWindow Constructor
 * ----------------------
 * Sets up the main UI:
 *  - Central widget
 *  - Modern dark theme
 *  - 3D OpenGL graph view
 *  - Control buttons bar
 */
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    // Set initial window size
    resize(1200, 800);

    // ============================================================
    // Central widget (MUST be created only once)
    // ============================================================
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    // ============================================================
    // Global application style (Modern Dark UI)
    // ============================================================
    qApp->setStyleSheet(R"(
        QMainWindow {
            background-color: #121212;
        }

        QWidget {
            color: #ffffff;
            font-family: Segoe UI;
            font-size: 14px;
        }

        QPushButton {
            background-color: #2d89ef;
            border: none;
            border-radius: 10px;
            padding: 12px 24px;
            font-weight: 600;
        }

        QPushButton:hover {
            background-color: #3ea6ff;
        }

        QPushButton:pressed {
            background-color: #1c5fb8;
        }

        QPushButton:disabled {
            background-color: #444;
            color: #888;
        }
    )");

    // ============================================================
    // Main vertical layout
    // ============================================================
    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(10);

    // ============================================================
    // OpenGL Graph Widget (3D View)
    // ============================================================
    graph = new GLGraph(this);
    graph->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Stretch = 1 ensures the graph fills available space
    mainLayout->addWidget(graph, 1);

    // ============================================================
    // Bottom control bar (buttons container)
    // ============================================================
    QWidget* bar = new QWidget(this);
    bar->setFixedHeight(70);

    QHBoxLayout* barLayout = new QHBoxLayout(bar);
    barLayout->setSpacing(15);

    // ============================================================
    // Buttons
    // ============================================================
    QPushButton* loadBtn = new QPushButton("Load Graph");
    QPushButton* mstBtn = new QPushButton("Show MST");
    QPushButton* clearBtn = new QPushButton("Clear");
    QPushButton* expMST = new QPushButton("Export MST");
    QPushButton* expSP = new QPushButton("Export Shortest Path");

    // Add buttons to bar
    barLayout->addWidget(loadBtn);
    barLayout->addWidget(mstBtn);
    barLayout->addWidget(clearBtn);
    barLayout->addWidget(expMST);
    barLayout->addWidget(expSP);

    // Add bar to main layout (fixed height)
    mainLayout->addWidget(bar, 0);

    // ============================================================
    // Signal–Slot Connections
    // ============================================================

    // Load graph from file
    connect(loadBtn, &QPushButton::clicked, this, [=]() {
        QString file = QFileDialog::getOpenFileName(
            this,
            "Load Graph",
            "",
            "Text Files (*.txt)"
        );

        if (!file.isEmpty()) {
            graph->loadFromFile(file);
        }
        });

    // Show Minimum Spanning Tree
    connect(mstBtn, &QPushButton::clicked, this, [=]() {
        graph->showMST();
        });

    // Clear graph and reset view
    connect(clearBtn, &QPushButton::clicked, this, [=]() {
        graph->clearGraph();
        });

    // Export MST to file (placeholder logic)
    connect(expMST, &QPushButton::clicked, this, [=]() {
        QString file = QFileDialog::getSaveFileName(
            this,
            "Export MST",
            "",
            "Text Files (*.txt)"
        );

        if (!file.isEmpty()) {
            qDebug() << "Export MST to:" << file;
        }
        });

    // Export Shortest Path to file (placeholder logic)
    connect(expSP, &QPushButton::clicked, this, [=]() {
        QString file = QFileDialog::getSaveFileName(
            this,
            "Export Shortest Path",
            "",
            "Text Files (*.txt)"
        );

        if (!file.isEmpty()) {
            qDebug() << "Export Shortest Path to:" << file;
        }
        });
}
