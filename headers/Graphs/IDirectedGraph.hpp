#ifndef I_DIRECTED_GRAPH_HPP
#define I_DIRECTED_GRAPH_HPP

#include "IGraph.hpp"

template <class T> 
class IDirectedGraph : public IGraph<T> {
public:

    /* Получение предшественников вершины */
    virtual DynamicArray<T> GetPredecessors(const T& vertex) const = 0;

    /* Кол-во Входящих вершин */
    virtual int GetInDegree(const T& vertex) const = 0;

    /* Кол-во ВЫходящих вершин */
    virtual int GetOutDegree(const T& vertex) const = 0;
};


#endif /* I_DIRECTED_GRAPH_HPP */
