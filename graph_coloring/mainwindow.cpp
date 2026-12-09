#include "mainwindow.h"
#include "node.h"
#include "edge.h"
#include "algorithms.h"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QStatusBar>
#include <QElapsedTimer>
#include <algorithm>
#include <QSet>

std::vector<std::vector<int>> buildAdjacencyList(const QList<Node*>& nodes) {
    int n = nodes.size();
    std::vector<std::vector<int>> adj(n);

    QHash<Node*, int> nodeToIndex;
    for (int i = 0; i < n; ++i) {
        nodeToIndex[nodes[i]] = i;
    }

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
    QPushButton *deleteEdgeBtn = new QPushButton("Удалить ребро (выделите две вершины)");
    connect(deleteEdgeBtn, &QPushButton::clicked, this, &MainWindow::removeEdge);

    algorithmCombo = new QComboBox;
    algorithmCombo->addItem("Жадная раскраска");
    algorithmCombo->addItem("Алгоритм DSATUR");
    algorithmCombo->addItem("rlf");
    algorithmCombo->addItem("Перебор с возвратом");
    algorithmCombo->addItem("Перебор с возвратом c эвристикой DSatur");
    algorithmCombo->addItem("Динамическое программирование по подмножествам");


    QPushButton *colorizeBtn = new QPushButton("Раскрасить");

    connect(addNodeBtn, &QPushButton::clicked, this, &MainWindow::addNode);
    connect(addEdgeBtn, &QPushButton::clicked, this, &MainWindow::addEdge);
    connect(colorizeBtn, &QPushButton::clicked, this, &MainWindow::applyColoring);

    QVBoxLayout *buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addNodeBtn);
    buttonLayout->addWidget(addEdgeBtn);
    buttonLayout->addWidget(deleteEdgeBtn);
    buttonLayout->addWidget(algorithmCombo);
    buttonLayout->addWidget(colorizeBtn);
    buttonLayout->addStretch();

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(view, 1);
    mainLayout->addLayout(buttonLayout);

    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

    statusBar = new QStatusBar(this);
    setStatusBar(statusBar);

    statusBar->showMessage("Готово");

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
    for (Edge* edge : source->edges()) {
        Node* other = (edge->get_source() == source) ? edge->get_dest() : edge->get_source();
        if (other == dest) {
            QMessageBox::warning(this, "Ошибка", "Между этими вершинами уже есть ребро.");
            return;
        }
    }
    Edge *edge = new Edge(source, dest);
    scene->addItem(edge);
}

void MainWindow::removeEdge()
{
    QList<QGraphicsItem*> selected = scene->selectedItems();
    if (selected.size() != 2) {
        QMessageBox::information(this, "Информация", "Выделите ровно две вершины.");
        return;
    }

    Node *node1 = qgraphicsitem_cast<Node*>(selected.first());
    Node *node2 = qgraphicsitem_cast<Node*>(selected.last());
    if (!node1 || !node2) {
        QMessageBox::warning(this, "Ошибка", "Выделены не вершины.");
        return;
    }
    if (node1 == node2) {
        QMessageBox::warning(this, "Ошибка", "Выделите две разные вершины.");
        return;
    }

    QList<Edge*> edgesToRemove;
    for (Edge* edge : node1->edges()) {
        Node* other = (edge->get_source() == node1) ? edge->get_dest() : edge->get_source();
        if (other == node2) {
            edgesToRemove.append(edge);
        }
    }

    if (edgesToRemove.isEmpty()) {
        QMessageBox::information(this, "Информация", "Между выделенными вершинами нет ребра.");
        return;
    }

    for (Edge* edge : edgesToRemove) {
        edge->get_source()->removeEdge(edge);
        edge->get_dest()->removeEdge(edge);
        scene->removeItem(edge);
        delete edge;
    }
}

void MainWindow::applyColoring()
{
    int index = algorithmCombo->currentIndex();
    switch (index) {
    case 0: greedyColoring(); break;
    case 1: dsaturColoring(); break;
    case 2: rlfColoring(); break;
    case 3: simpleBacktrack(); break;
    case 4: dsaturBacktrack(); break;
    case 5: mask_dp(); break;
    default: break;
    }
}



void MainWindow::greedyColoring() {
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);
    QElapsedTimer timer;
    timer.start();

    std::vector<int> colors = GreedySequental(adj);
    qint64 elapsed = timer.nsecsElapsed();

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }

    int colorCount = 0;
    if (!colors.empty()) {
        int maxColor = *std::max_element(colors.begin(), colors.end());
        colorCount = maxColor + 1;
    }

    statusBar->showMessage(QString("Жадная раскраска: %1 цветов, время %2 нс")
                               .arg(colorCount)
                               .arg(elapsed));
}

void MainWindow::dsaturColoring()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);
    QElapsedTimer timer;
    timer.start();

    std::vector<int> colors = dsatur(adj);
    qint64 elapsed = timer.nsecsElapsed();

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }

    int colorCount = 0;
    if (!colors.empty()) {
        int maxColor = *std::max_element(colors.begin(), colors.end());
        colorCount = maxColor + 1;
    }

    statusBar->showMessage(QString("DSATUR: %1 цветов, время %2 нс")
                               .arg(colorCount)
                               .arg(elapsed));
}

void MainWindow::rlfColoring()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);
    QElapsedTimer timer;
    timer.start();

    std::vector<int> colors = rlf_graph_coloring(adj);
    qint64 elapsed = timer.nsecsElapsed();

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }

    int colorCount = 0;
    if (!colors.empty()) {
        int maxColor = *std::max_element(colors.begin(), colors.end());
        colorCount = maxColor + 1;
    }

    statusBar->showMessage(QString("RLF: %1 цветов, время %2 нс")
                               .arg(colorCount)
                               .arg(elapsed));
}

void MainWindow::simpleBacktrack()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);
    QElapsedTimer timer;
    timer.start();

    std::vector<int> colors = SimpleBacktrack(adj);
    qint64 elapsed = timer.nsecsElapsed();

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }

    int colorCount = 0;
    if (!colors.empty()) {
        int maxColor = *std::max_element(colors.begin(), colors.end());
        colorCount = maxColor + 1;
    }

    statusBar->showMessage(QString("Перебор с возвратом: %1 цветов, время %2 нс")
                               .arg(colorCount)
                               .arg(elapsed));
}

void MainWindow::dsaturBacktrack()
{
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);
    QElapsedTimer timer;
    timer.start();

    std::vector<int> colors = DsaturBacktrack(adj);
    qint64 elapsed = timer.nsecsElapsed();

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }

    int colorCount = 0;
    if (!colors.empty()) {
        int maxColor = *std::max_element(colors.begin(), colors.end());
        colorCount = maxColor + 1;
    }

    statusBar->showMessage(QString("Перебор с возвратом (DSatur): %1 цветов, время %2 нс")
                               .arg(colorCount)
                               .arg(elapsed));
}


void MainWindow::mask_dp() {
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> lst = buildAdjacencyList(nodes);
    int n = lst.size();
    std::vector<std::vector<bool>> adj(n, std::vector<bool>(n));
    for (int i=0;i<n;i++)
        for (int j : lst[i])
            adj[i][j] = true;
    QElapsedTimer timer;
    timer.start();

    std::vector<int> colors = Mask_dp(adj);
    qint64 elapsed = timer.nsecsElapsed();

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }

    int colorCount = 0;
    if (!colors.empty()) {
        int maxColor = *std::max_element(colors.begin(), colors.end());
        colorCount = maxColor + 1;
    }

    statusBar->showMessage(QString("ДП по подмаскам: %1 цветов, время %2 нс")
                               .arg(colorCount)
                               .arg(elapsed));
}