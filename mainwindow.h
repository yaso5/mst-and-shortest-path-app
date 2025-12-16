#pragma once

#include <QMainWindow>

// Forward declarations to reduce compile time
class QPushButton;
class GLGraph;

/*
 * MainWindow
 * ----------
 * This class represents the main application window.
 * It holds the OpenGL graph view and all UI control buttons.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /*
     * Constructor
     * ----------
     * Creates the main window and initializes the UI.
     *
     * @param parent Optional parent widget
     */
    explicit MainWindow(QWidget* parent = nullptr);

private:
    /*
     * Central widget
     * --------------
     * Acts as the container for layouts and UI elements.
     * NOTE: This widget must only be created ONCE.
     */
    QWidget* central;

    /*
     * Graph view
     * ----------
     * OpenGL widget responsible for rendering the 3D graph.
     */
    GLGraph* graph;
    GLGraph* view;

    /*
     * Control buttons
     * ---------------
     * Used to interact with the graph.
     */
    QPushButton* loadBtn;       // Load graph from file
    QPushButton* mstBtn;        // Show Minimum Spanning Tree
    QPushButton* shortestBtn;   // Show shortest path
    QPushButton* clearBtn;      // Clear graph and view
    QPushButton* expMST;        // Export MST to file
    QPushButton* expSP;         // Export shortest path to file
};
