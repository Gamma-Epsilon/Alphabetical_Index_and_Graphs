#ifndef DFS_GRAPH_ITERATOR_HPP
#define DFS_GRAPH_ITERATOR_HPP

#include "../Iterator.hpp"
#include "../../Graphs/IGraph.hpp"
#include "../../BaseSequences/DynamicArray.hpp"
#include "../../Trees/AvlTree.hpp"

template <class T>
class DFSGraphIterator : public Iterator<T> {
private:
    /* Исходный граф */
    const IGraph<T>& graph;

    /* Стек вершин */
    DynamicArray<T> stack;

    /* Множество посещенных вершин */
    AvlTree<T> visited;

    /* Возвращаемая вершина */
    T currentVertex {};

    /* Пропуск посещенных вершин */
    void SkipVisited();

public:
    /* Конструктор */
    DFSGraphIterator(const IGraph<T>& graph, const T& startVertex);

    /* Операции */
    bool HasNext()  const override;
    const T& Next() override;
};

#include "../../../sources/Iterators/GraphIterators/DFSGraphIterator.tpp"

#endif /* DFS_GRAPH_ITERATOR_HPP */