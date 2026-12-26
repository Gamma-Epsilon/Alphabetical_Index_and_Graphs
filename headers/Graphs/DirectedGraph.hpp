#ifndef DIRECTED_GRAPH_HPP
#define DIRECTED_GRAPH_HPP

#include "IDirectedGraph.hpp"
#include "../Dictionary/TreeDictionary.hpp"
#include "../Trees/AvlTree.hpp"
#include "../KeyValue.hpp"


template <class T>
class DirectedGraph : public IDirectedGraph<T> {
private:
    /* Разреженная матрица исходящих связей */
    TreeDictionary<T, AvlTree<T>, AvlTree<KeyValue<T, AvlTree<T>>>> outgoing;

    /* Разреженная матрица входящих связей */
    TreeDictionary<T, AvlTree<T>, AvlTree<KeyValue<T, AvlTree<T>>>> incoming;

public: 
    /* Конструктор */
    DirectedGraph() = default;

    /* Копирование */
    DirectedGraph(const DirectedGraph& other)            = default;
    DirectedGraph& operator=(const DirectedGraph& other) = default;

    /* Перемещение */
    DirectedGraph(DirectedGraph&& other)            noexcept = default;
    DirectedGraph& operator=(DirectedGraph&& other) noexcept = default;

    /* Добавление и удаление вершин */
    bool AddVertex(const T& vertex);
    bool RemoveVertex(const T& vertex);

    /* Добавление и удаление дуг */
    bool AddEdge(const T& from, const T& to);
    bool RemoveEdge(const T& from, const T& to);

    /* Количество вершин и дуг */
    int GetVertexCount() const override;
    int GetEdgeCount()   const override;

    /* Проверка существования вершины и дуги */
    bool ContainsVertex(const T& vertex)          const override;
    bool ContainsEdge(const T& from, const T& to) const override;

    /* Получение соседей вершины */
    DynamicArray<T> GetNeighbors(const T& vertex) const override;

    /* Получение предшественников вершины */
    DynamicArray<T> GetPredecessors(const T& vertex) const override;

    /* Количество входящих и исходящих дуг */
    int GetInDegree(const T& vertex)  const override;
    int GetOutDegree(const T& vertex) const override;

    /* Итераторы */
    UniquePtr<Iterator<T>> GetVertexIterator()     const override;
    UniquePtr<Iterator<Edge<T>>> GetEdgeIterator() const override; 
    
};


#include "../../sources/Graphs/DirectedGraph.tpp"

#endif /* DIRECTED_GRAPH_HPP */