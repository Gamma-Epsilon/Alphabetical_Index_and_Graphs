#ifndef GRAPH_CONNECTED_COMPONENTS_TPP
#define GRAPH_CONNECTED_COMPONENTS_TPP

#include "../../headers/GraphAlgorithms/GraphConnectedComponents.hpp"


/* Поиск компонент связности неориентированного графа */
template <template <class> class Traversal, class T> 
DynamicArray<DynamicArray<T>> GraphCOnnectedComponents(const IUndirectedGraph<T>& graph) {
    DynamicArray<DynamicArray<T>> components; 
    AvlTree<T> visited; // 	Предотвращает повторный запуск обхода уже найденной компоненты

    UniquePtr<Iterator<T>> vertices = graph.GetVertexIterator(); 

    /* Перебираем все вершины графа */
    while(vertices->HasNext()) {
        const T& startVertex = vertices->Next(); 

        /* Пропускаем вершины уже найденных компонент */
        if(visited.Find(startVertex) != nullptr) continue; 

        DynamicArray<T> component; 
        Traversal<T> traversal(graph, startVertex);

        /* Все достижимые вершины образуют одну компоненту */
        while(traversal.HasNext()) {
            const T& vertex = traversal.Next(); 

            visited.Insert(vertex);
            component.Append(vertex);
        }

        components.Append(component); 
    } // while

    return components;
}


#endif /* GRAPH_CONNECTED_COMPONENTS_TPP */