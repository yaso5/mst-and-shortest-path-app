cmake_minimum_required(VERSION 3.16)

project(Graph3D_CIE_FINAL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGLWidgets)
find_package(OpenGL REQUIRED)

qt_add_executable(Graph3D_CIE_FINAL
    main.cpp
    mainwindow.h
    mainwindow.cpp
    glgraph.h
    glgraph.cpp
    graph.h
    graph.cpp
)

target_link_libraries(Graph3D_CIE_FINAL
    PRIVATE
        Qt6::Widgets
        Qt6::OpenGLWidgets
        OpenGL::GL
)
