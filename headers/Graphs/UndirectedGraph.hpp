#ifndef UNDIRECTED_GRAPH_HPP
#define UNDIRECTED_GRAPH_HPP

#include "IUndirectedGraph.hpp"
#include "../Dictionary/TreeDictionary.hpp"
#include "../Trees/AvlTree.hpp"
#include "../KeyValue.hpp"

template <class T>
class UndirectedGraph : public IUndirectedGraph<T> {
private:
    /* Разреженная матрица смежности */
    TreeDictionary<T, AvlTree<T>, AvlTree<KeyValue<T, AvlTree<T>>>> adjacency;

public: 
    /* Конструктор */
    UndirectedGraph() = default;

    /* Копирование */
    UndirectedGraph(const UndirectedGraph& other)            = default;
    UndirectedGraph& operator=(const UndirectedGraph& other) = default;

    /* Перемещение */
    UndirectedGraph(UndirectedGraph&& other)            noexcept = default;
    UndirectedGraph& operator=(UndirectedGraph&& other) noexcept = default;

    /* Добавление и удаление вершин */
    bool AddVertex(const T& vertex);
    bool RemoveVertex(const T& vertex);

    /* Добавление и удаление рёбер */
    bool AddEdge(const T& from, const T& to);
    bool RemoveEdge(const T& from, const T& to);

    /* Кол-во вершин и ребер */
    int GetVertexCount() const override; 
    int GetEdgeCount()   const override; 

    /* Наличие вершины и ребра */
    bool ContainsVertex(const T& vertex)          const override; 
    bool ContainsEdge(cosnt T& from, const T& to) const override;
    
    /* Получение соседей вершин */
    DynamicArray<T> GetNeighbors(const T& vertex) const override; 

    /* Получение степени вершины */
    int GetDegree(const T& vertex) const override; 

    /* Итераторы */
    UniquePtr<Iterator<T>> GetVertexIterator()     const override; 
    UniquePtr<Iterator<Edge<T>>> GetEdgeIterator() const override;

};


#include "../../sources/Graphs/UndirectedGraph.tpp"

#endif /* UNDIRECTED_GRAPH_HPP */