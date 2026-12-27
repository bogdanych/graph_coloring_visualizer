#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QList>

class QGraphicsView;
class QPushButton;
class QComboBox;
class QSpinBox;
class Node;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addNode();
    void addEdge();
    void removeEdge();
    void applyColoring();
    void generateRandomGraph();

private:
    QStatusBar *statusBar;
    QGraphicsScene *scene;
    QGraphicsView *view;
    QComboBox *algorithmCombo;
    QSpinBox *vertexCountSpin;
    QSpinBox *edgeCountSpin;
    QList<Node*> nodes;

    void clearGraph();
    void greedyColoring();
    void dsaturColoring();
    void randomColoring();
    void rlfColoring();
    void simpleBacktrack();
    void dsaturBacktrack();
    void mask_dp();
    void tabucol();
};

#endif
