#ifndef I_UNDIRECTED_GRAPH_HPP
#define I_UNDIRECTED_GRAPH_HPP

#include "IGraph.hpp"

template <class T>
class IUndirectedGraph : public IGraph<T> {
public: 

    /* Получение степени вершины */
    virtual int GetDegree(const T& vertex) const = 0;
};



#endif /* I_UNDIRECTED_GRAPH_HPP */