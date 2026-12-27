#ifndef GRAPH_MAP_WHERE_REDUCE_TPP
#define GRAPH_MAP_WHERE_REDUCE_TPP

#include "../../headers/Graphs/GraphMapWhereReduce.hpp"
#include "../../headers/Dictionary/TreeDictionary.hpp"
#include "../../headers/Trees/AvlTree.hpp"
#include "../../headers/KeyValue.hpp"
#include "../../headers/Exceptions.hpp"


/* Преобразование вершин графа с сохранением связей */
template <template <class> class Graph, class T, class Transform>
Graph<T> GraphMap(const Graph<T>& source, Transform transform) {
    Graph<T> result; 
    TreeDictionary<T, T, AvlTree<KeyValue<T, T>>> mappedVertices;

    UniquePtr<Iterator<T>> vertexIterator = source.GetVertexIterator();

    /* Преобразование вершин и сохранение соответствий между значениями */
    while(vertexIterator->HasNext()) {
        const T& vertex = vertexIterator->Next(); 
        T mappedVertex  = transform(vertex);

        mappedVertices.Add(vertex, mappedVertex);

        /* Вершины с одинаковым результатом преобразования объединяются */
        result.AddVertex(mappedVertex);
    }

    UniquePtr<Iterator<Edge<T>>> edgeIterator = source.GetEdgeIterator();

    /* Восстановление связей между преобразованными вершинами */
    while(edgeIterator->HasNext()) {
        const Edge<T>& edge = edgeIterator->Next(); 

        const T& from = mappedVertices.Get(edge.from);
        const T& to   = mappedVertices.Get(edge.to);

        /* Петли сохраняются, повторные связи не добавляются */
        result.AddEdge(from, to);
    }

    return result;
}


/* Отбор вершин графа по заданному условию */
template <template <class> class Graph, class T, class Predicate>
Graph<T> GraphWhere(const Graph<T>& source, Predicate predicate) {
    Graph<T> result; 

    UniquePtr<Iterator<T>> vertexIterator = source.GetVertexIterator();

    /* Добавление вершин, удовлетворяющих условию */
    while(vertexIterator->HasNext()) {
        const T& vertex = vertexIterator->Next();

        if(predicate(vertex)) result.AddVertex(vertex);
    }

    UniquePtr<Iterator<Edge<T>>> edgeIterator = source.GetEdgeIterator();

    /* Сохранение связей между отобранными вершинами */
    while(edgeIterator->HasNext()) {
        const Edge<T>& edge = edgeIterator->Next();

        if(result.ContainsVertex(edge.from) && result.ContainsVertex(edge.to)) {
            result.AddEdge(edge.from, edge.to);
        }
    }

    return result;
}


/* Свертка значений вершин графа */
template <class T, class Operation> 
T GraphReduce(const IGraph<T>& source, T initial, Operation operation) {
    UniquePtr<Iterator<T>> iterator = source.GetVertexIterator();

    /* Обработка вершин в порядке возрастания значений */
    while(iterator->HasNext()) {
        initial = operation(iterator->Next(), initial);
    }
    
    return initial;
}


#endif /* GRAPH_MAP_WHERE_REDUCE_TPP */