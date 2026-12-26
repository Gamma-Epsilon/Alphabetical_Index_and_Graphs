#ifndef I_GRAPH_HPP
#define I_GRAPH_HPP

#include "../BaseSequences/DynamicArray.hpp"
#include "../Iterators/Iterator.hpp"
#include "../Pointers/UniquePtr.hpp"


template <class T>
struct Edge {
    T from;
    T to;
};


template <class T> 
class IGraph {
public: 

    /* Деструктор */
    virtual ~IGraph() = default; 

    /* Количество вершин и ребер */
    virtual int GetVertexCount() const = 0;
    virtual int GetEdgeCount()   const = 0;

    /* Проверка существования вершины и ребра */
    virtual bool ContainsVertex(const T& vertex)          const = 0;
    virtual bool ContainsEdge(const T& from, const T& to) const = 0;

    /* Получение всех соседей */
    virtual DynamicArray<T> GetNeighbors(const T& vertex) const = 0;

    /* Итераторы */
    virtual UniquePtr<Iterator<T>> GetVertexIterator()     const = 0;
    virtual UniquePtr<Iterator<Edge<T>>> GetEdgeIterator() const = 0;
};


#endif /* I_GRAPH_HPP */