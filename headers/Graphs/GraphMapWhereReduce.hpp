#ifndef GRAPH_MAP_WHERE_REDUCE_HPP
#define GRAPH_MAP_WHERE_REDUCE_HPP

#include "IGraph.hpp"

/* Доп. операции над графами */
template <template <class> class Graph, class T, class Transform>
Graph<T> GraphMap(const Graph<T>& source, Transform transform);

template <template <class> class Graph, class T, class Predicate>
Graph<T> GraphWhere(const Graph<T>& source, Predicate predicate);

template <class T, class Operation>
T GraphReduce(const IGraph<T>& source, T initial, Operation operation);


#include "../../sources/Graphs/GraphMapWhereReduce.tpp"

#endif /* GRAPH_MAP_WHERE_REDUCE_HPP */