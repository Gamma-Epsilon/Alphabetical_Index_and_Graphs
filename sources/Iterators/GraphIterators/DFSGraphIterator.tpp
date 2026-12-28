#ifndef DFS_GRAPH_ITERATOR_TPP
#define DFS_GRAPH_ITERATOR_TPP

#include "../../../headers/Iterators/GraphIterators/DFSGraphIterator.hpp"
#include "../../../headers/Exceptions.hpp"

/* Конструктор */
template <class T>
DFSGraphIterator<T>::DFSGraphIterator(const IGraph<T>& graph, const T& startVertex) : graph(graph) {
    if(!graph.ContainsVertex(startVertex)) throw VertexDoesNotExist("DFSGraphIterator - start vertex is absent");

    stack.Append(startVertex);
}

/* Пропуск посещённых вершин */
template <class T>
void DFSGraphIterator<T>::SkipVisited() {
    while(stack.GetLength() > 0 && visited.Find(stack.GetLast()) != nullptr) {
        stack.RemoveAt(stack.GetLength() - 1);
    }
}


/* Проверка наличия следующей вершины */
template <class T>
bool DFSGraphIterator<T>::HasNext() const {
    return stack.GetLength() > 0;
}

/* Получение следующей вершины */
template <class T>
const T& DFSGraphIterator<T>::Next() {
    if(!HasNext()) throw IteratorDoesNotHaveNext("DFSGraphIterator::Next - no next vertex");

    currentVertex = stack.GetLast(); 
    stack.RemoveAt(stack.GetLength() - 1);

    visited.Insert(currentVertex);

    DynamicArray<T> neighbors = graph.GetNeighbors(currentVertex);

    /* Добавляем соседей в обратном порядке (поскольку LIFO) */
    for(int i = neighbors.GetLength() - 1; i >= 0; i--) {
        if(visited.Find(neighbors[i]) == nullptr) stack.Append(neighbors[i]);
    }

    SkipVisited();

    return currentVertex;
}


#endif /* DFS_GRAPH_ITERATOR_TPP */