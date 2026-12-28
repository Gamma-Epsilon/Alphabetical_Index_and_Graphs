#ifndef BFS_GRAPH_ITERATOR_TPP
#define BFS_GRAPH_ITERATOR_TPP

#include "../../../headers/Iterators/GraphIterators/BFSGraphIterator.hpp"
#include "../../../headers/Exceptions.hpp"

/* Конструктор */
template <class T>
BFSGraphIterator<T>::BFSGraphIterator(const IGraph<T>& graph, const T& startVertex) : graph(graph) {
    if(!graph.ContainsVertex(startVertex)) throw VertexDoesNotExist("BFSGraphIterator - start vertex is absent");

    queue.Append(startVertex);
    visited.Insert(startVertex);
}

/* Проверка наличия следующей вершины */
template <class T>
bool BFSGraphIterator<T>::HasNext() const {
    return queue.GetLength() > 0;
}

/* Получение следующей вершины */
template <class T>
const T& BFSGraphIterator<T>::Next() {
    if(!HasNext()) throw IteratorDoesNotHaveNext("BFSGraphIterator::Next - no next vertex");

    currentVertex = queue.GetFirst();
    queue.RemoveAt(0);

    DynamicArray<T> neighbors = graph.GetNeighbors(currentVertex);

    /* Добавляем в прямом порядке (поскольку FIFO) */
    for(int i = 0; i < neighbors.GetLength(); i++) {
        if(visited.Insert(neighbors[i])) queue.Append(neighbors[i]);
    }

    return currentVertex;
}

#endif /* BFS_GRAPH_ITERATOR_TPP */