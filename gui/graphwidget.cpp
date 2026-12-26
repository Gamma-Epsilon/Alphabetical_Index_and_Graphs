#include "graphwidget.h"
#include "structuregraphics.h"
#include "Iterators/BFSGraphIterator.hpp"
#include "Iterators/DFSGraphIterator.hpp"
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainterPath>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <cmath>
#include <limits>
#include <map>
#include <stdexcept>
#include <type_traits>

namespace {
/* Создаёт поле с подписью для экранного диктора */
QLineEdit* makeInput(QWidget* parent, const QString& name, const QString& label) {
    auto* input = new QLineEdit(parent);
    input->setObjectName(name);
    input->setPlaceholderText(label);
    input->setAccessibleName(label);
    return input;
}

/* Читает вершину в выбранном типе данных */
template <class T>
T readVertex(const QLineEdit& input) {
    QString text = input.text().trimmed();
    if(text.isEmpty()) throw std::invalid_argument("Введите значение узла.");

    bool valid = false;
    if constexpr(std::is_same_v<T, int>) {
        const int value = text.toInt(&valid);
        if(!valid) throw std::invalid_argument("Введите корректное целое число в диапазоне int.");
        return value;
    } else if constexpr(std::is_same_v<T, double>) {
        text.replace(',', '.');
        const double value = text.toDouble(&valid);
        if(!valid || !std::isfinite(value)) throw std::invalid_argument("Введите конечное дробное число.");
        return value;
    } else {
        return text.toStdString();
    }
}

/* Сохраняет точность числовых подписей */
QString vertexLabel(int value) { return QString::number(value); }
QString vertexLabel(double value) { return QString::number(value, 'g', std::numeric_limits<double>::max_digits10); }
QString vertexLabel(const std::string& value) { return QString::fromStdString(value); }

/* Рисует стрелку в направлении конца дуги */
void drawArrow(QGraphicsScene& scene, const QPointF& end, const QPointF& direction, const QColor& color) {
    const QPointF normal(-direction.y(), direction.x());
    const QPointF base = end - direction * 11;
    QPolygonF arrow;
    arrow << end << base + normal * 5 << base - normal * 5;
    scene.addPolygon(arrow, QPen(color), QBrush(color));
}

/* Рисует петли и связи между вершинами */
void drawConnection(QGraphicsScene& scene, const QPointF& from, const QPointF& to,
                    double radius, bool directed, bool reciprocal) {
    const QColor color(90, 100, 115);
    if(from == to) {
        const double halfWidth = radius / 2;
        const double edgeHeight = std::sqrt(radius * radius - halfWidth * halfWidth);
        const QPointF start = from + QPointF(-halfWidth, -edgeHeight);
        const QPointF end = from + QPointF(halfWidth, -edgeHeight);
        const QPointF leftControl = from + QPointF(-halfWidth - 30, -radius - 65);
        const QPointF rightControl = from + QPointF(halfWidth + 30, -radius - 65);

        QPainterPath loop(start);
        loop.cubicTo(leftControl, rightControl, end);
        scene.addPath(loop, QPen(color, 2));
        if(directed) {
            const QLineF tangent(rightControl, end);
            drawArrow(scene, end, (end - rightControl) / tangent.length(), color);
        }
        return;
    }

    const QLineF centerLine(from, to);
    const QPointF direction = (to - from) / centerLine.length();
    const QPointF normal(-direction.y(), direction.x());
    const double offset = reciprocal ? 8 : 0;
    const double trim = std::sqrt(radius * radius - offset * offset);
    const QPointF start = from + direction * trim + normal * offset;
    const QPointF end = to - direction * trim + normal * offset;
    scene.addLine(QLineF(start, end), QPen(color, 2));
    if(directed) drawArrow(scene, end, direction, color);
}
}

/* Создаёт экран редактирования и обхода графа */
GraphWidget::GraphWidget(QWidget* parent) : QWidget(parent) {
    setObjectName(QStringLiteral("graphWidget"));
    auto* layout = new QVBoxLayout(this);
    auto* choices = new QHBoxLayout;
    graphType = new QComboBox(this);
    graphType->setObjectName(QStringLiteral("graphTypeComboBox"));
    graphType->addItems({QStringLiteral("Ориентированный граф"), QStringLiteral("Неориентированный граф")});
    dataType = new QComboBox(this);
    dataType->setObjectName(QStringLiteral("graphDataTypeComboBox"));
    dataType->addItems({QStringLiteral("Целое число"), QStringLiteral("Дробное число"), QStringLiteral("Строка")});
    choices->addWidget(new QLabel(QStringLiteral("Вид"), this));
    choices->addWidget(graphType);
    choices->addWidget(new QLabel(QStringLiteral("Тип данных"), this));
    choices->addWidget(dataType);
    choices->addStretch();
    layout->addLayout(choices);

    QHBoxLayout* operations = new QHBoxLayout;
    QLabel* operationLabel = new QLabel(QStringLiteral("Операции с графом"), this);
    graphOperation = new QComboBox(this);
    graphOperation->setObjectName(QStringLiteral("graphOperationComboBox"));
    graphOperation->setAccessibleName(operationLabel->text());
    operationLabel->setBuddy(graphOperation);
    graphOperation->addItems({QStringLiteral("Вставка узла"), QStringLiteral("Вставка дуги"),
        QStringLiteral("Удаление узла"), QStringLiteral("Обход графа"), QStringLiteral("Очистка графа")});
    operations->addWidget(operationLabel);
    operations->addWidget(graphOperation);
    operations->addStretch();
    layout->addLayout(operations);

    QStackedWidget* operationPages = new QStackedWidget(this);
    layout->addWidget(operationPages);

    QWidget* vertexPage = new QWidget(operationPages);
    QHBoxLayout* vertices = new QHBoxLayout(vertexPage);
    vertices->setContentsMargins(0, 0, 0, 0);
    vertexInput = makeInput(this, QStringLiteral("graphVertexInput"), QStringLiteral("Значение узла"));
    auto* addVertexButton = new QPushButton(QStringLiteral("Добавить узел"), this);
    addVertexButton->setObjectName(QStringLiteral("graphAddVertexButton"));
    auto* clearButton = new QPushButton(QStringLiteral("Очистить граф"), this);
    clearButton->setObjectName(QStringLiteral("graphClearButton"));
    vertices->addWidget(vertexInput, 1);
    vertices->addWidget(addVertexButton);
    operationPages->addWidget(vertexPage);

    QWidget* edgePage = new QWidget(operationPages);
    QHBoxLayout* edges = new QHBoxLayout(edgePage);
    edges->setContentsMargins(0, 0, 0, 0);
    edgeFrom = makeInput(this, QStringLiteral("graphEdgeFrom"), QStringLiteral("Начало связи"));
    edgeTo = makeInput(this, QStringLiteral("graphEdgeTo"), QStringLiteral("Конец связи"));
    addEdgeButton = new QPushButton(this);
    addEdgeButton->setObjectName(QStringLiteral("graphAddEdgeButton"));
    edges->addWidget(edgeFrom, 1);
    edges->addWidget(edgeTo, 1);
    edges->addWidget(addEdgeButton);
    operationPages->addWidget(edgePage);

    QWidget* removalPage = new QWidget(operationPages);
    QHBoxLayout* removal = new QHBoxLayout(removalPage);
    removal->setContentsMargins(0, 0, 0, 0);
    removalInput = makeInput(this, QStringLiteral("graphRemovalInput"), QStringLiteral("Значение удаляемого узла"));
    removeButton = new QPushButton(QStringLiteral("Удалить узел"), this);
    removeButton->setObjectName(QStringLiteral("graphRemoveVertexButton"));
    removal->addWidget(removalInput, 1);
    removal->addWidget(removeButton);
    operationPages->addWidget(removalPage);

    QWidget* traversalPage = new QWidget(operationPages);
    QHBoxLayout* traversal = new QHBoxLayout(traversalPage);
    traversal->setContentsMargins(0, 0, 0, 0);
    traversal->addWidget(new QLabel(QStringLiteral("Метод обхода"), this));
    traversalMethod = new QComboBox(this);
    traversalMethod->setObjectName(QStringLiteral("graphTraversalMethodComboBox"));
    traversalMethod->addItems({QStringLiteral("DFS"), QStringLiteral("BFS")});
    traversalStart = makeInput(this, QStringLiteral("graphTraversalStart"), QStringLiteral("Начальная вершина"));
    traversalButton = new QPushButton(QStringLiteral("Пройти граф"), this);
    traversalButton->setObjectName(QStringLiteral("graphTraversalButton"));
    traversal->addWidget(traversalMethod);
    traversal->addWidget(traversalStart, 1);
    traversal->addWidget(traversalButton);
    operationPages->addWidget(traversalPage);

    QWidget* clearPage = new QWidget(operationPages);
    QHBoxLayout* clearing = new QHBoxLayout(clearPage);
    clearing->setContentsMargins(0, 0, 0, 0);
    clearing->addWidget(clearButton);
    clearing->addStretch();
    operationPages->addWidget(clearPage);
    connect(graphOperation, &QComboBox::currentIndexChanged, operationPages, &QStackedWidget::setCurrentIndex);

    layout->addWidget(new QLabel(QStringLiteral("При смене вида графа или типа данных граф очищается."), this));

    status = new QLabel(this);
    status->setObjectName(QStringLiteral("graphStatus"));
    status->setTextFormat(Qt::PlainText);
    status->setWordWrap(true);
    layout->addWidget(status);
    view = new StructureGraphicsView(this);
    view->setObjectName(QStringLiteral("graphGraphicsView"));
    layout->addWidget(view, 1);
    traversalView = new QGraphicsView(this);
    traversalView->setScene(new QGraphicsScene(traversalView));
    traversalView->setObjectName(QStringLiteral("graphTraversalView"));
    traversalView->setAccessibleName(QStringLiteral("Порядок обхода графа"));
    traversalView->setRenderHint(QPainter::Antialiasing);
    traversalView->setBackgroundBrush(Qt::white);
    traversalView->setFixedHeight(160);
    traversalView->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    layout->addWidget(traversalView);

    connect(graphType, &QComboBox::currentIndexChanged, this, &GraphWidget::resetGraph);
    connect(dataType, &QComboBox::currentIndexChanged, this, &GraphWidget::resetGraph);
    connect(clearButton, &QPushButton::clicked, this, &GraphWidget::resetGraph);
    connect(addVertexButton, &QPushButton::clicked, this, [this]() { perform(Action::AddVertex, *vertexInput); });
    connect(vertexInput, &QLineEdit::returnPressed, addVertexButton, &QPushButton::click);
    connect(addEdgeButton, &QPushButton::clicked, this, [this]() { perform(Action::AddEdge, *edgeFrom); });
    connect(edgeTo, &QLineEdit::returnPressed, addEdgeButton, &QPushButton::click);
    connect(removeButton, &QPushButton::clicked, this, [this]() { perform(Action::RemoveVertex, *removalInput); });
    connect(removalInput, &QLineEdit::returnPressed, removeButton, &QPushButton::click);
    connect(traversalButton, &QPushButton::clicked, this, [this]() { perform(Action::Traverse, *traversalStart); });
    connect(traversalStart, &QLineEdit::returnPressed, traversalButton, &QPushButton::click);
    connect(traversalMethod, &QComboBox::currentIndexChanged, this, &GraphWidget::clearTraversal);
    connect(traversalStart, &QLineEdit::textChanged, this, &GraphWidget::clearTraversal);
    resetGraph();
}

/* Создаёт пустой граф выбранного вида и типа значений */
void GraphWidget::resetGraph() {
    const bool directed = graphType->currentIndex() == 0;
    if(dataType->currentIndex() == 0) {
        if(directed) graph.emplace<DirectedGraph<int>>();
        else graph.emplace<UndirectedGraph<int>>();
    } else if(dataType->currentIndex() == 1) {
        if(directed) graph.emplace<DirectedGraph<double>>();
        else graph.emplace<UndirectedGraph<double>>();
    } else {
        if(directed) graph.emplace<DirectedGraph<std::string>>();
        else graph.emplace<UndirectedGraph<std::string>>();
    }
    for(auto* input : {vertexInput, edgeFrom, edgeTo, removalInput, traversalStart}) input->clear();
    graphOperation->setItemText(1, directed ? QStringLiteral("Вставка дуги") : QStringLiteral("Вставка ребра"));
    addEdgeButton->setText(directed ? QStringLiteral("Добавить дугу") : QStringLiteral("Добавить ребро"));
    status->clear();
    clearTraversal();
    updateActions(0);
    std::visit([this](const auto& selected) { drawGraph(selected); }, graph);
}

/* Обновляет доступность операций по числу вершин */
void GraphWidget::updateActions(int vertexCount) {
    addEdgeButton->setEnabled(vertexCount >= 1);
    removeButton->setEnabled(vertexCount > 0);
    traversalButton->setEnabled(vertexCount > 0);
}

/* Убирает результат предыдущего обхода */
void GraphWidget::clearTraversal() {
    traversalView->scene()->clear();
    traversalView->hide();
}

/* Передаёт действие графу выбранного типа и показывает ошибки ввода */
void GraphWidget::perform(Action action, const QLineEdit& input) {
    try {
        std::visit([&](auto& selected) {
            applyAction(selected, action, input);
        }, graph);
    } catch(const std::exception& error) {
        status->setText(QString::fromUtf8(error.what()));
    }
}

/* Выполняет добавление, удаление или обход без изменения алгоритмов графа */
template <template <class> class Graph, class T>
void GraphWidget::applyAction(Graph<T>& selected, Action action, const QLineEdit& input) {
    const T vertex = readVertex<T>(input);
    switch(action) {
        case Action::AddVertex:
            if(!selected.AddVertex(vertex)) throw std::invalid_argument("Такой узел уже есть в графе.");
            vertexInput->clear();
            status->setText(QStringLiteral("Узел добавлен."));
            break;
        case Action::AddEdge: {
            const T target = readVertex<T>(*edgeTo);
            if(!selected.ContainsVertex(vertex) || !selected.ContainsVertex(target))
                throw std::invalid_argument("Сначала добавьте обе вершины.");
            if(!selected.AddEdge(vertex, target)) throw std::invalid_argument("Такая связь уже есть в графе.");
            edgeFrom->clear();
            edgeTo->clear();
            status->setText(QStringLiteral("Связь добавлена."));
            break;
        }
        case Action::RemoveVertex:
            if(!selected.RemoveVertex(vertex)) throw std::invalid_argument("Узел с таким значением не найден.");
            removalInput->clear();
            status->setText(QStringLiteral("Узел удалён."));
            break;
        case Action::Traverse:
            drawTraversal(selected, vertex);
            return;
    }
    clearTraversal();
    updateActions(selected.GetVertexCount());
    drawGraph(selected);
}

/* Рисует все вершины графа и его связи */
template <class T>
void GraphWidget::drawGraph(const IGraph<T>& selected) {
    auto& scene = *view->scene();
    scene.clear();
    const int count = selected.GetVertexCount();
    if(count == 0) {
        scene.addSimpleText(QStringLiteral("Граф пуст"));
    } else {
        DynamicArray<T> vertices;
        vertices.Reserve(count);
        const QFontMetrics metrics(font());
        double radius = 30;
        auto iterator = selected.GetVertexIterator();
        while(iterator->HasNext()) {
            const auto& vertex = iterator->Next();
            radius = qMax(radius, (metrics.horizontalAdvance(vertexLabel(vertex)) + 20) / 2.0);
            vertices.Append(vertex);
        }

        const double pi = std::acos(-1.0);
        const double circleRadius = count > 1 ? (2 * radius + 42) / (2 * std::sin(pi / count)) : 0;
        std::map<T, QPointF> positions;
        for(int i = 0; i < vertices.GetLength(); ++i) {
            const double angle = 2 * pi * i / count - pi / 2;
            positions.emplace(vertices[i], QPointF(circleRadius * std::cos(angle), circleRadius * std::sin(angle)));
        }

        const bool directed = graphType->currentIndex() == 0;
        auto edges = selected.GetEdgeIterator();
        while(edges->HasNext()) {
            const auto& edge = edges->Next();
            const bool reciprocal = directed && selected.ContainsEdge(edge.to, edge.from);
            drawConnection(scene, positions.at(edge.from), positions.at(edge.to), radius, directed, reciprocal);
        }

        for(const auto& [vertex, position] : positions) {
            const QString label = vertexLabel(vertex);
            auto* circle = scene.addEllipse(-radius, -radius, 2 * radius, 2 * radius,
                QPen(QColor(45, 65, 95), 2), QBrush(QColor(225, 237, 255)));
            circle->setPos(position);
            circle->setZValue(1);
            auto* text = scene.addSimpleText(label, font());
            text->setPos(position - QPointF(text->boundingRect().width() / 2, text->boundingRect().height() / 2));
            text->setZValue(2);
        }
    }
    scene.setSceneRect(scene.itemsBoundingRect().adjusted(-24, -24, 24, 24));
    view->fitScene();
}

/* Показывает вершины в порядке выдачи выбранного итератора */
template <class T>
void GraphWidget::drawTraversal(const IGraph<T>& selected, const T& start) {
    if(!selected.ContainsVertex(start)) throw std::invalid_argument("Начальная вершина не найдена.");

    UniquePtr<Iterator<T>> iterator = traversalMethod->currentIndex() == 0
        ? UniquePtr<Iterator<T>>(new DFSGraphIterator<T>(selected, start))
        : UniquePtr<Iterator<T>>(new BFSGraphIterator<T>(selected, start));
    DynamicArray<QString> values;
    while(iterator->HasNext()) values.Append(vertexLabel(iterator->Next()));
    drawTraversalSequence(*traversalView, values, font());
    status->clear();
}
