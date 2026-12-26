#ifndef GRAPH_EDGE_ITERATOR_HPP
#define GRAPH_EDGE_ITERATOR_HPP

#include "Iterator.hpp"
#include "../Graphs/IGraph.hpp"
#include "../Trees/AvlTree.hpp"
#include "../Pointers/UniquePtr.hpp"
#include "../KeyValue.hpp"

template <class T>
class GraphEdgeIterator : public Iterator<Edge<T>> {
private:
    /* Итератор по строкам матрицы смежности */
    UniquePtr<Iterator<KeyValue<T, AvlTree<T>>>> rows;

    /* Итератор по соседям текущей вершины */
    UniquePtr<Iterator<T>> neighbors;

    /* Ориентированность графа */
    bool isDirected;

    /* Текущая вершин и следующая */
    const T* currentVertex = nullptr;
    const T* nextNeighbor  = nullptr;

    /* Возвращаемое ребро */
    Edge<T> currentEdge{};
    
    /* Подготовка следующего ребра */
    void PrepareNext();

public: 
    /* Конструктор */
    GraphEdgeIterator(UniquePtr<Iterator<KeyValue<T, AvlTree<T>>>> iterator, bool isDirected);

    /* Операции */
    bool HasNext() const override;
    const Edge<T>& Next() override;
};

#include "../../sources/Iterators/GraphEdgeIterator.tpp"

#endif /* GRAPH_EDGE_ITERATOR_HPP */