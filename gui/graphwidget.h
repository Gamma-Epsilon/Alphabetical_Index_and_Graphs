#ifndef GRAPH_WIDGET_H
#define GRAPH_WIDGET_H

#include "Graphs/DirectedGraph.hpp"
#include "Graphs/UndirectedGraph.hpp"
#include <QWidget>
#include <string>
#include <variant>

class QComboBox;
class QGraphicsView;
class QLabel;
class QLineEdit;
class QPushButton;
class QPlainTextEdit;
class StructureGraphicsView;

class GraphWidget : public QWidget {
public:
    explicit GraphWidget(QWidget* parent = nullptr);

private:
    enum class Action { AddVertex, AddEdge, RemoveVertex, Traverse, Map, Where, Reduce };

    void resetGraph();
    void updateRules();
    void clearResult();
    void clearTraversal();
    void updateActions(int vertexCount);
    void perform(Action action, const QLineEdit& input);
    template <template <class> class Graph, class T>
    void applyAction(Graph<T>& selected, Action action, const QLineEdit& input);
    template <template <class> class Graph, class T>
    void applyGraphOperation(const Graph<T>& selected, Action action, const T& value);
    template <class T> void drawGraph(const IGraph<T>& selected, StructureGraphicsView& target);
    template <class T> void drawTraversal(const IGraph<T>& selected, const T& start);

    std::variant<DirectedGraph<int>, UndirectedGraph<int>, DirectedGraph<double>, UndirectedGraph<double>,
                 DirectedGraph<std::string>, UndirectedGraph<std::string>> graph;
    QComboBox* graphType;
    QComboBox* dataType;
    QComboBox* graphOperation;
    QComboBox* traversalMethod;
    QComboBox* operationRule;
    QLineEdit* operationInput;
    QLineEdit* vertexInput;
    QLineEdit* edgeFrom;
    QLineEdit* edgeTo;
    QLineEdit* removalInput;
    QLineEdit* traversalStart;
    QPushButton* addEdgeButton;
    QPushButton* removeButton;
    QPushButton* traversalButton;
    QLabel* status;
    QLabel* originalTitle;
    StructureGraphicsView* view;
    QWidget* resultPanel;
    QLabel* resultTitle;
    StructureGraphicsView* resultView;
    QPlainTextEdit* resultText;
    QGraphicsView* traversalView;
};

#endif /* GRAPH_WIDGET_H */
