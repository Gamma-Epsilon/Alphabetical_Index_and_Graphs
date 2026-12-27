#ifndef EDGE_ITERATOR_TPP
#define EDGE_ITERATOR_TPP

#include "../../headers/Iterators/EdgeIterator.hpp"
#include "../../headers/Exceptions.hpp"


/* Конструктор */
template <class T>
EdgeIterator<T>::EdgeIterator(const IGraph<T>& graph, bool isDirected) : graph(graph), vertices(graph.GetVertexIterator()), isDirected(isDirected) {
    PrepareNext();
}

/* Подготовка следующего ребра */
template <class T> 
void EdgeIterator<T>::PrepareNext() {
    while(true) {
        /* Перебираем соседей текущей вершины */
        while(nextNeighbor < neighbors.GetLength()) {
            /* В неориентированном графе пропускаем повторные рёбра */
            if(isDirected || !(neighbors[nextNeighbor] < *currentVertex)) return;

            nextNeighbor++;
        }

        /* Все вершины и их соседи обработаны? */
        if(!vertices->HasNext()) {
            currentVertex = nullptr;
            return;
        }

        /* Переход к следующей вершине и получение её соседей */
        currentVertex = &vertices->Next();
        neighbors     = graph.GetNeighbors(*currentVertex);
        nextNeighbor  = 0;
    } // while(true)
}

/* Проверка наличия следующего ребра */
template <class T>
bool EdgeIterator<T>::HasNext() const {
    return currentVertex != nullptr;
}

/* Получение следующего ребра */
template <class T>
const Edge<T>& EdgeIterator<T>::Next() {
    if(!HasNext()) throw IteratorDoesNotHaveNext("EdgeIterator::Next - no next edge");

    currentEdge = {*currentVertex, neighbors[nextNeighbor]};
    nextNeighbor++;

    PrepareNext();

    return currentEdge;
}

#endif /* EDGE_ITERATOR_TPP */