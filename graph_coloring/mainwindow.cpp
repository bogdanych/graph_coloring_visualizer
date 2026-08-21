#include "mainwindow.h"
#include "node.h"
#include "edge.h"
#include "algorithms.cpp"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QRandomGenerator>

// Функция адаптор
std::vector<std::vector<int>> buildAdjacencyList(const QList<Node*>& nodes) {
    int n = nodes.size();
    std::vector<std::vector<int>> adj(n);

    // Создаем временное отображение Node* -> index
    QHash<Node*, int> nodeToIndex;
    for (int i = 0; i < n; ++i) {
        nodeToIndex[nodes[i]] = i;
    }

    // Заполняем список смежности
    for (int i = 0; i < n; ++i) {
        Node* node = nodes[i];
        for (Edge* edge : node->edges()) {
            Node* neighbor = (edge->get_source() == node) ? edge->get_dest() : edge->get_source();
            if (neighbor) {
                int neighborIndex = nodeToIndex[neighbor];
                adj[i].push_back(neighborIndex);
            }
        }
    }
    return adj;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    scene = new QGraphicsScene(this);
    scene->setSceneRect(-400, -300, 800, 600);

    view = new QGraphicsView(scene);
    view->setRenderHint(QPainter::Antialiasing);
    view->setDragMode(QGraphicsView::RubberBandDrag);
    view->setBackgroundBrush(Qt::white);

    QPushButton *addNodeBtn = new QPushButton("Добавить вершину");
    QPushButton *addEdgeBtn = new QPushButton("Добавить ребро (выделите две вершины)");

    algorithmCombo = new QComboBox;
    algorithmCombo->addItem("Жадная раскраска");
    algorithmCombo->addItem("Алгоритм DSATUR");
    algorithmCombo->addItem("Случайная (демо)");
    algorithmCombo->addItem("rlf");
    algorithmCombo->addItem("Перебор с возвратом");
    algorithmCombo->addItem("Перебор с возвратом c эвристикой DSatur");

    QPushButton *colorizeBtn = new QPushButton("Раскрасить");

    connect(addNodeBtn, &QPushButton::clicked, this, &MainWindow::addNode);
    connect(addEdgeBtn, &QPushButton::clicked, this, &MainWindow::addEdge);
    connect(colorizeBtn, &QPushButton::clicked, this, &MainWindow::applyColoring);

    QVBoxLayout *buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addNodeBtn);
    buttonLayout->addWidget(addEdgeBtn);
    buttonLayout->addWidget(algorithmCombo);
    buttonLayout->addWidget(colorizeBtn);
    buttonLayout->addStretch();

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(view, 1);
    mainLayout->addLayout(buttonLayout);

    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

    resize(900, 600);
    setWindowTitle("Визуализатор графов – раскраска");
}

MainWindow::~MainWindow() {}

void MainWindow::addNode()
{
    Node *node = new Node;
    qreal x = QRandomGenerator::global()->bounded(-300, 300);
    qreal y = QRandomGenerator::global()->bounded(-200, 200);
    node->setPos(x, y);
    scene->addItem(node);
    nodes << node;
}

void MainWindow::addEdge()
{
    QList<QGraphicsItem*> selected = scene->selectedItems();
    if (selected.size() != 2) {
        QMessageBox::information(this, "Информация", "Выделите ровно две вершины.");
        return;
    }
    Node *source = qgraphicsitem_cast<Node*>(selected.first());
    Node *dest   = qgraphicsitem_cast<Node*>(selected.last());
    if (!source || !dest) {
        QMessageBox::warning(this, "Ошибка", "Выделены не вершины.");
        return;
    }
    if (source == dest) {
        QMessageBox::warning(this, "Ошибка", "Нельзя соединить вершину саму с собой.");
        return;
    }
    Edge *edge = new Edge(source, dest);
    scene->addItem(edge);
}

void MainWindow::applyColoring()
{
    int index = algorithmCombo->currentIndex();
    switch (index) {
    case 0: greedyColoring(); break;
    case 1: dsaturColoring(); break;
    case 2: randomColoring(); break;
    case 3: rlfColoring(); break;
    case 4: simpleBacktrack(); break;
    case 5: dsaturBacktrack(); break;
    default: break;
    }
}

void MainWindow::randomColoring()
{
    // Назначаем случайные номера цветов от 1 до 7
    for (Node *node : nodes) {
        int colorNum = QRandomGenerator::global()->bounded(1, 8); // 1..7
        node->setNumber(colorNum);
    }
}

void MainWindow::greedyColoring() {
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);

    std::vector<int> colors = GreedySequental(adj);

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }
}


void MainWindow::dsaturColoring()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);

    std::vector<int> colors = dsatur(adj);

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }
}

void MainWindow::rlfColoring()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);

    std::vector<int> colors = rlf_graph_coloring(adj);

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }
}

void MainWindow::simpleBacktrack()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);

    std::vector<int> colors = SimpleBacktrack(adj);

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }
}

void MainWindow::dsaturBacktrack()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);

    std::vector<int> colors = DsaturBacktrack(adj);

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }
}
