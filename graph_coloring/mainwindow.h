#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QList>
#include <vector>

class QGraphicsView;
class QPushButton;
class QComboBox;
class QSpinBox;
class QString;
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

    using ColoringFunc = std::vector<int> (*)(const std::vector<std::vector<int>>&);

    void clearGraph();
    void runColoring(ColoringFunc func, const QString& name);
};

#endif
