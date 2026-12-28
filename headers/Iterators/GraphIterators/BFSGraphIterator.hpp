#ifndef BFS_GRAPH_ITERATOR_HPP
#define BFS_GRAPH_ITERATOR_HPP

#include "../Iterator.hpp"
#include "../../Graphs/IGraph.hpp"
#include "../../BaseSequences/LinkedList.hpp"
#include "../../Trees/AvlTree.hpp"


template <class T>
class BFSGraphIterator : public Iterator<T> {
private:
    /* Исходный граф */
    const IGraph<T>& graph;

    /* Очередь вершин */
    LinkedList<T> queue;

    /* Множество посещённых вершин */
    AvlTree<T> visited;

    /* Возвращаемая вершина */
    T currentVertex {};

public:
    /* Конструктор */
    BFSGraphIterator(const IGraph<T>& graph, const T& startVertex);

    /* Операции */
    bool HasNext()  const override;
    const T& Next() override;
};


#include "../../../sources/Iterators/GraphIterators/BFSGraphIterator.tpp"

#endif /* BFS_GRAPH_ITERATOR_HPP */