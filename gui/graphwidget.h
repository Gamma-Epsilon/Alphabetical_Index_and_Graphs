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
class StructureGraphicsView;

class GraphWidget : public QWidget {
public:
    explicit GraphWidget(QWidget* parent = nullptr);

private:
    enum class Action { AddVertex, AddEdge, RemoveVertex, Traverse };

    void resetGraph();
    void clearTraversal();
    void updateActions(int vertexCount);
    void perform(Action action, const QLineEdit& input);
    template <template <class> class Graph, class T>
    void applyAction(Graph<T>& selected, Action action, const QLineEdit& input);
    template <class T> void drawGraph(const IGraph<T>& selected);
    template <class T> void drawTraversal(const IGraph<T>& selected, const T& start);

    std::variant<DirectedGraph<int>, UndirectedGraph<int>, DirectedGraph<double>, UndirectedGraph<double>,
                 DirectedGraph<std::string>, UndirectedGraph<std::string>> graph;
    QComboBox* graphType;
    QComboBox* dataType;
    QComboBox* graphOperation;
    QComboBox* traversalMethod;
    QLineEdit* vertexInput;
    QLineEdit* edgeFrom;
    QLineEdit* edgeTo;
    QLineEdit* removalInput;
    QLineEdit* traversalStart;
    QPushButton* addEdgeButton;
    QPushButton* removeButton;
    QPushButton* traversalButton;
    QLabel* status;
    StructureGraphicsView* view;
    QGraphicsView* traversalView;
};

#endif /* GRAPH_WIDGET_H */
