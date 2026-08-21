QT       += core widgets gui
CONFIG   += c++17
TARGET    = graph_visualizer
TEMPLATE  = app

SOURCES += main.cpp mainwindow.cpp node.cpp edge.cpp \
    algorithms.cpp
HEADERS += mainwindow.h node.h edge.h
