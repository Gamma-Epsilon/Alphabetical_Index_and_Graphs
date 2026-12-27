#ifndef GRAPH_CONNECTED_COMPONENTS_HPP
#define GRAPH_CONNECTED_COMPONENTS_HPP

#include "../Graphs/IUndirectedGraph.hpp"
#include "../Iterators/DFSGraphIterator.hpp"
#include "../Iterators/BFSGraphIterator.hpp"
#include "../Trees/AvlTree.hpp"

/* Поиск КС неориентированного графа */
template <template <class> class Traversal, class T> 
DynamicArray<DynamicArray<T>> GraphConnectedComponents(const IUndirectedGraph<T>& graph);


#include "../../sources/GraphAlgorithms/GraphConnectedComponents.tpp"

#endif /* GRAPH_CONNECTED_COMPONENTS_HPP */