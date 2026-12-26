#ifndef GRAPH_EDGE_ITERATOR_TPP
#define GRAPH_EDGE_ITERATOR_TPP

#include <utility>

#include "../../headers/Iterators/GraphEdgeIterator.hpp"
#include "../../headers/Exceptions.hpp"


/* Конструктор */
template <class T>
GraphEdgeIterator<T>::GraphEdgeIterator(UniquePtr<Iterator<KeyValue<T, AvlTree<T>>>> iterator, bool isDirected) : rows(std::move(iterator)), isDirected(isDirected) {
    PrepareNext();
}

/* Подготовка следующего ребра */
template <class T> 
void GraphEdgeIterator<T>::PrepareNext() {
    nextNeighbor = nullptr; 

    while(true) {
        while(neighbors && neighbors->HasNext()) {
            const T& neighbor = neighbors->Next(); 

            /* Следует ли возвращать очередное ребро при обходе? */
            if(isDirected || !(neighbor < *currentVertex)) {
                /* 
                Для ориентированного графа isDirected == true, поэтому возвращаются все дуги
                Для неориентированного допускаем равенство соседа и текущей вершины для допущения петли
                */

                nextNeighbor = &neighbor; 
                return;
            }
        } // while

        if(!rows->HasNext()) return; 

        const KeyValue<T, AvlTree<T>>& entry = rows->Next(); 

        currentVertex = &entry.key; 
        neighbors = entry.value.GetIterator(TraversalOrder::LeftRootRight);

    } // while(true)
}

/* Проверка наличия следующего ребра */
template <class T> 
bool GraphEdgeIterator<T>::HasNext() const {
    return nextNeighbor != nullptr; 
}

/* Получение следующего узла */
template <class T> 
const Edge<T>& GraphEdgeIterator<T>::Next() {
    if(!HasNext()) throw IteratorDoesNotHaveNext("GraphEdgeIterator::Next - No next edge");

    currentEdge = {*currentVertex, *nextNeighbor};

    PrepareNext(); 

    return currentEdge;
}

#endif /* GRAPH_EDGE_ITERATOR_TPP */