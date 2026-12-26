#ifndef DIRECTED_GRAPH_TPP
#define DIRECTED_GRAPH_TPP

#include "../../headers/Graphs/DirectedGraph.hpp"
#include "../../headers/Iterators/GraphEdgeIterator.hpp"
#include "../../headers/Exceptions.hpp"


/* Добавление вершины */
template <class T>
bool DirectedGraph<T>::AddVertex(const T& vertex) {
    if(ContainsVertex(vertex)) return false;

    outgoing.Add(vertex, AvlTree<T>{});

    /* Удаляем вершину из первой матрицы при ошибке добавления во вторую */
    try {
        incoming.Add(vertex, AvlTree<T>{});
    } catch(...) {
        outgoing.Remove(vertex);
        throw;
    }

    return true;
}

/* Удаление вершины и всех её дуг */
template <class T>
bool DirectedGraph<T>::RemoveVertex(const T& vertex) {
    if(!ContainsVertex(vertex)) return false;

    DynamicArray<T> neighbors    = GetNeighbors(vertex);
    DynamicArray<T> predecessors = GetPredecessors(vertex);

    /* Удаление исходящих дуг */
    for(int i = 0; i < neighbors.GetLength(); i++) {
        RemoveEdge(vertex, neighbors[i]);
    }

    /* Удаление входящих дуг */
    for(int i = 0; i < predecessors.GetLength(); i++) {
        RemoveEdge(predecessors[i], vertex);
    }

    incoming.Remove(vertex);
    outgoing.Remove(vertex);

    return true;
}

/* Добавление дуги */
template <class T> 
bool DirectedGraph<T>::AddEdge(const T& from, const T& to) {
    if(!(from < to) && !(to < from))                 return false;
    if(!ContainsVertex(from) || !ContainsVertex(to)) return false;

    AvlTree<T>& fromNeighbors  = outgoing.Get(from);
    AvlTree<T>& toPredecessors = incoming.Get(to);

    if(!fromNeighbors.Insert(to)) return false;

    /* Восстанавливаем исходящие связи при ошибке добавления входящей */
    try {
        toPredecessors.Insert(from);
    } catch(...) {
        fromNeighbors.Remove(to);
        throw;
    }

    return true;
}

/* Удаление дуги */
template <class T>
bool DirectedGraph<T>::RemoveEdge(const T& from, const T& to) {
    if(!ContainsVertex(from) || !ContainsVertex(to)) return false;

    AvlTree<T>& fromNeighbors  = outgoing.Get(from);
    AvlTree<T>& toPredecessors = incoming.Get(to);

    if(!fromNeighbors.Remove(to)) return false; 

    toPredecessors.Remove(from);
    return true; 
}


/* Кол-во вершин */
template <class T>
int DirectedGraph<T>::GetVertexCount() const {
    return outgoing.GetCount();
}

/* Количество дуг */
template <class T>
int DirectedGraph<T>::GetEdgeCount() const {
    int count = 0;
    UniquePtr<Iterator<KeyValue<T, AvlTree<T>>>> iterator = outgoing.GetIterator();

    while(iterator->HasNext()) count += iterator->Next().value.GetCount();

    return count;
}


/* Проверка наличия вершины */
template <class T>
bool DirectedGraph<T>::ContainsVertex(const T& vertex) const {
    return outgoing.ContainsKey(vertex);
}

template <class T>
bool DirectedGraph<T>::ContainsEdge(const T& from, const T& to) const {
    if(!ContainsVertex(from)) return false;

    return outgoing.Get(from).Find(to) != nullptr;
}



/* Получение соседей вершины */
template <class T> 
DynamicArray<T> DirectedGraph<T>::GetNeighbors(const T& vertex) const {
    if(!ContainsVertex(vertex)) throw VertexDoesNotExist("DirectedGraph::GetNeighbors - vertex is absent");

    const AvlTree<T>& neighbors = outgoing.Get(vertex);
    DynamicArray<T> result;
    result.Reserve(neighbors.GetCount());

    UniquePtr<Iterator<T>> iterator = neighbors.GetIterator(TraversalOrder::LeftRootRight);

    while(iterator->HasNext()) result.Append(iterator->Next());

    return result;
}

/* Получение предшественников вершины */
template <class T>
DynamicArray<T> DirectedGraph<T>::GetPredecessors(const T& vertex) const {
    if(!ContainsVertex(vertex)) throw VertexDoesNotExist("DirectedGraph::GetPredecessors - vertex is absent");

    const AvlTree<T>& predecessors = incoming.Get(vertex);
    DynamicArray<T> result;
    result.Reserve(predecessors.GetCount());

    UniquePtr<Iterator<T>> iterator = predecessors.GetIterator(TraversalOrder::LeftRootRight);

    while(iterator->HasNext()) result.Append(iterator->Next());

    return result;
}

/* Кол-во входящих/исходящих дуг */
template <class T>
int DirectedGraph<T>::GetInDegree(const T& vertex) const {
    if(!ContainsVertex(vertex)) throw VertexDoesNotExist("DirectedGraph::GetInDegree - vertex is absent");

    return incoming.Get(vertex).GetCount();
}

template <class T>
int DirectedGraph<T>::GetOutDegree(const T& vertex) const {
    if(!ContainsVertex(vertex)) throw VertexDoesNotExist("DirectedGraph::GetOutDegree - vertex is absent");

    return outgoing.Get(vertex).GetCount();
}

/* Получение итератора по вершинам */
template <class T> 
UniquePtr<Iterator<T>> DirectedGraph<T>::GetVertexIterator() const {
    return outgoing.GetKeyIterator();
}

/* Получение итератора по дугам */
template <class T>
UniquePtr<Iterator<Edge<T>>> DirectedGraph<T>::GetEdgeIterator() const {
    return UniquePtr<Iterator<Edge<T>>>(new GraphEdgeIterator<T>(outgoing.GetIterator(), true));
}

#endif /* DIRECTED_GRAPH_TPP */