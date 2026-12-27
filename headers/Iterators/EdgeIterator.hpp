#ifndef EDGE_ITERATOR_HPP
#define EDGE_ITERATOR_HPP

#include "Iterator.hpp"
#include "../Graphs/IGraph.hpp"
#include "../BaseSequences/DynamicArray.hpp"
#include "../Pointers/UniquePtr.hpp"

template <class T>
class EdgeIterator : public Iterator<Edge<T>> {
private:
    /* Исходный граф и итератор по его вершинам */
    const IGraph<T>& graph;
    UniquePtr<Iterator<T>> vertices;

    /* Соседи текущей вершины и индекс следующего соседа */
    DynamicArray<T> neighbors;
    int nextNeighbor = 0;

    /* Ориентированность графа */
    bool isDirected;

    /* Текущая вершина */
    const T* currentVertex = nullptr;

    /* Возвращаемое ребро */
    Edge<T> currentEdge{};
    
    /* Подготовка следующего ребра */
    void PrepareNext();

public: 
    /* Конструктор */
    EdgeIterator(const IGraph<T>&, bool isDirected);

    /* Операции */
    bool HasNext() const override;
    const Edge<T>& Next() override;
};

#include "../../sources/Iterators/EdgeIterator.tpp"

#endif /* EDGE_ITERATOR_HPP */