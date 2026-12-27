#include "mainwindow.h"
#include "node.h"
#include "edge.h"
#include "algorithms.h"
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QStatusBar>
#include <QElapsedTimer>
#include <algorithm>
#include <random>
#include <utility>
#include <vector>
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
    scene->setSceneRect(-300, -200, 600, 400);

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
    algorithmCombo->addItem("RLF");
    algorithmCombo->addItem("TabuCol");
    algorithmCombo->addItem("Перебор с возвратом");
    algorithmCombo->addItem("Перебор с возвратом c эвристикой DSatur");

    QPushButton *colorizeBtn = new QPushButton("Раскрасить");

    vertexCountSpin = new QSpinBox;
    vertexCountSpin->setRange(1, 1000);
    vertexCountSpin->setValue(5);
    edgeCountSpin = new QSpinBox;
    edgeCountSpin->setRange(0, 10000);
    edgeCountSpin->setValue(5);
    QPushButton *randomGraphBtn = new QPushButton("Создать случайный граф");

    connect(addNodeBtn, &QPushButton::clicked, this, &MainWindow::addNode);
    connect(addEdgeBtn, &QPushButton::clicked, this, &MainWindow::addEdge);
    connect(colorizeBtn, &QPushButton::clicked, this, &MainWindow::applyColoring);
    connect(randomGraphBtn, &QPushButton::clicked, this, &MainWindow::generateRandomGraph);

    QHBoxLayout *vertexLayout = new QHBoxLayout;
    vertexLayout->addWidget(new QLabel("Вершин:"));
    vertexLayout->addWidget(vertexCountSpin);
    QHBoxLayout *edgeLayout = new QHBoxLayout;
    edgeLayout->addWidget(new QLabel("Рёбер:"));
    edgeLayout->addWidget(edgeCountSpin);

    QVBoxLayout *buttonLayout = new QVBoxLayout;
    buttonLayout->addWidget(addNodeBtn);
    buttonLayout->addWidget(addEdgeBtn);
    buttonLayout->addWidget(deleteEdgeBtn);
    buttonLayout->addWidget(algorithmCombo);
    buttonLayout->addWidget(colorizeBtn);
    buttonLayout->addStretch();
    buttonLayout->addLayout(vertexLayout);
    buttonLayout->addLayout(edgeLayout);
    buttonLayout->addWidget(randomGraphBtn);


    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addWidget(view, 1);
    mainLayout->addLayout(buttonLayout);

    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

    statusBar = new QStatusBar(this);
    setStatusBar(statusBar);

    statusBar->showMessage("Готово");

    resize(1000, 600);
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

void MainWindow::clearGraph()
{
    // Сначала удаляем все рёбра (Edge сам добавляет/удаляет себя в списках вершин)
    for (Node *node : nodes) {
        const QList<Edge*> incident = node->edges(); // копия, т.к. список будет меняться
        for (Edge *edge : incident) {
            Node *other = (edge->get_source() == node) ? edge->get_dest() : edge->get_source();
            if (other) {
                other->removeEdge(edge);
            }
            node->removeEdge(edge);
            scene->removeItem(edge);
            delete edge;
        }
    }
    for (Node *node : nodes) {
        scene->removeItem(node);
        delete node;
    }
    nodes.clear();
    scene->clearSelection();
}

void MainWindow::generateRandomGraph()
{
    int n = vertexCountSpin->value();
    int m = edgeCountSpin->value();
    int maxEdges = n * (n - 1) / 2;

    if (m > maxEdges) {
        QMessageBox::warning(this, "Предупреждение",
                             QString("Указано рёбер: %1, но для %2 вершин максимально возможно %3 рёбер.")
                                 .arg(m).arg(n).arg(maxEdges));
        return;
    }

    clearGraph();

    // Располагаем вершины в случайных позициях (с попытками избежать наложений)
    const qreal minDist = 40.0;
    const int maxAttempts = 200;
    for (int i = 0; i < n; ++i) {
        Node *node = new Node;
        qreal x = 0;
        qreal y = 0;
        for (int attempt = 0; attempt < maxAttempts; ++attempt) {
            x = QRandomGenerator::global()->bounded(-300, 300);
            y = QRandomGenerator::global()->bounded(-200, 200);
            bool tooClose = false;
            for (Node *existing : nodes) {
                qreal dx = existing->pos().x() - x;
                qreal dy = existing->pos().y() - y;
                if (dx * dx + dy * dy < minDist * minDist) {
                    tooClose = true;
                    break;
                }
            }
            if (!tooClose) {
                break;
            }
        }
        node->setPos(x, y);
        scene->addItem(node);
        nodes << node;
    }

    // Все возможные рёбра: n*(n-1)/2 пар (i, j), i < j
    std::vector<std::pair<int, int>> possibleEdges;
    possibleEdges.reserve(maxEdges);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            possibleEdges.emplace_back(i, j);
        }
    }

    std::mt19937 rng(std::random_device{}());
    std::shuffle(possibleEdges.begin(), possibleEdges.end(), rng);

    // Берём первые m рёбер из перемешанного списка
    for (int k = 0; k < m; ++k) {
        int i = possibleEdges[k].first;
        int j = possibleEdges[k].second;
        Edge *edge = new Edge(nodes[i], nodes[j]);
        scene->addItem(edge);
    }

    statusBar->showMessage(QString("Создан случайный граф: %1 вершин, %2 рёбер").arg(n).arg(m));
}

void MainWindow::applyColoring()
{
    int index = algorithmCombo->currentIndex();
    switch (index) {
    case 0: greedyColoring(); break;
    case 1: dsaturColoring(); break;
    case 2: rlfColoring(); break;
    case 3: tabucol(); break;
    case 4: simpleBacktrack(); break;
    case 5: dsaturBacktrack(); break;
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



void MainWindow::tabucol() {
    if (nodes.isEmpty()) return;

    std::vector<std::vector<int>> adj = buildAdjacencyList(nodes);
    QElapsedTimer timer;
    timer.start();

    std::vector<int> colors = Tabucol(adj);
    qint64 elapsed = timer.nsecsElapsed();

    for (int i = 0; i < nodes.size(); i++) {
        nodes[i]->setNumber(colors[i] + 1);
    }

    int colorCount = 0;
    if (!colors.empty()) {
        int maxColor = *std::max_element(colors.begin(), colors.end());
        colorCount = maxColor + 1;
    }

    statusBar->showMessage(QString("tabucol: %1 цветов, время %2 нс")
                               .arg(colorCount)
                               .arg(elapsed));
}