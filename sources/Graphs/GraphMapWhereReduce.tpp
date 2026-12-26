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
}

#endif /* GRAPH_MAP_WHERE_REDUCE_TPP */