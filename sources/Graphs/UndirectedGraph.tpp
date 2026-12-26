#ifndef UNDIRECTED_GRAPH_TPP
#define UNDIRECTED_GRAPH_TPP

#include "../../headers/Graphs/UndirectedGraph.hpp"
#include "../../headers/Iterators/GraphEdgeIterator.hpp"
#include "../../headers/Exceptions.hpp"

/* Добавление вершины */
template <class T>
bool UndirectedGraph<T>::AddVertex(const T& vertex) {
    if(ContainsVertex(vertex)) return false;

    adjacency.Add(vertex, AvlTree<T>{});
    return true;
}

/* Удаление вершины и всех её рёбер */
template <class T>
bool UndirectedGraph<T>::RemoveVertex(const T& vertex) {
    if(!ContainsVertex(vertex)) return false;

    DynamicArray<T> neighbors = GetNeighbors(vertex);
    /* 
    RemoveEdge() изменяет AVL-дерево соседей, 
    => обход этого дерева итератором непосредственно во время удаления 
    мог бы привести к инвалидированию итератора, поэтому создаем копию
    */

    for(int i = 0; i < neighbors.GetLength(); i++) {
        RemoveEdge(vertex, neighbors[i]);
    }

    adjacency.Remove(vertex);
    return true; 
}


/* Добавление ребра */
template <class T>
bool UndirectedGraph<T>::AddEdge(const T& from, const T& to) {
    if(!ContainsVertex(from) || !ContainsVertex(to)) return false;

    /* Ссылки на AVL-деревья соседей */
    AvlTree<T>& fromNeighbors = adjacency.Get(from);
    AvlTree<T>& toNeighbors   = adjacency.Get(to);
    
    if(!fromNeighbors.Insert(to)) return false;

    /* Петля хранится в одной строке матрицы */
    if(&fromNeighbors == &toNeighbors) return true;

    /* Восстанавливаем первую строку при ошибке вставки во вторую */
    try {
        toNeighbors.Insert(from);
    } catch(...) {
        fromNeighbors.Remove(to);
        throw;
    }

    return true;
}

/* Удаление ребра */
template <class T>
bool UndirectedGraph<T>::RemoveEdge(const T& from, const T& to) {
    if(!ContainsVertex(from) || !ContainsVertex(to)) return false;

    AvlTree<T>& fromNeighbors = adjacency.Get(from);
    AvlTree<T>& toNeighbors   = adjacency.Get(to);

    if(!fromNeighbors.Remove(to)) return false;

    if(&fromNeighbors != &toNeighbors) toNeighbors.Remove(from);

    return true; 
}


/* Количество вершин */
template <class T>
int UndirectedGraph<T>::GetVertexCount() const {
    return adjacency.GetCount();
}

/* Количество ребер */
template <class T>
int UndirectedGraph<T>::GetEdgeCount() const {
    long long count = 0;
    UniquePtr<Iterator<KeyValue<T, AvlTree<T>>>> iterator = adjacency.GetIterator();

    while(iterator->HasNext()) {
        const KeyValue<T, AvlTree<T>>& entry = iterator->Next();
        count += entry.value.GetCount();

        /* Петля учитывается в степени вершины дважды */
        if(entry.value.Find(entry.key) != nullptr) count++;
    }
    
    /* Каждое ребро хранится в двух строках матрицы */
    return count / 2; 
}

/* Проверка наличия вершины */
template <class T>
bool UndirectedGraph<T>::ContainsVertex(const T& vertex) const {
    return adjacency.ContainsKey(vertex);
}

/* Проверка наличия ребра */
template <class T>
bool UndirectedGraph<T>::ContainsEdge(const T& from, const T& to) const {
    if(!ContainsVertex(from)) return false;

    return adjacency.Get(from).Find(to) != nullptr;
}

/* Получение соседей вершины */
template <class T>
DynamicArray<T> UndirectedGraph<T>::GetNeighbors(const T& vertex) const {
    if(!ContainsVertex(vertex)) throw VertexDoesNotExist("UndirectedGraph::GetNeighbors - vertex is absent");

    const AvlTree<T>& neighbors = adjacency.Get(vertex);
    DynamicArray<T> result; 
    result.Reserve(neighbors.GetCount());

    UniquePtr<Iterator<T>> iterator = neighbors.GetIterator(TraversalOrder::LeftRootRight);

    while(iterator->HasNext()) result.Append(iterator->Next());

    return result; 
}

/* Получение степени вершины */
template <class T>
int UndirectedGraph<T>::GetDegree(const T& vertex) const {
    if(!ContainsVertex(vertex)) throw VertexDoesNotExist("UndirectedGraph::GetDegree - vertex is absent");

    const AvlTree<T>& neighbors = adjacency.Get(vertex);

    return adjacency.Get(vertex).GetCount() + (neighbors.Find(vertex) != nullptr ? 1 : 0);
    
    /* 
    Петля увеличивает степень вершины на два, 
    поскольку оба её конца инцидентны одной вершине
    */
}


/* Получение итератора по вершинам */
template <class T>
UniquePtr<Iterator<T>> UndirectedGraph<T>::GetVertexIterator() const {
    return adjacency.GetKeyIterator();
}

/* Получение итератора по рёбрам */
template <class T>
UniquePtr<Iterator<Edge<T>>> UndirectedGraph<T>::GetEdgeIterator() const {
    return UniquePtr<Iterator<Edge<T>>>(new GraphEdgeIterator<T>(adjacency.GetIterator(), false));
}


#endif /* UNDIRECTED_GRAPH_TPP */