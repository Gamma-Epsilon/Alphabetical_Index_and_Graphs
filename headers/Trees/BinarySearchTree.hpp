#ifndef BINARY_SEARCH_TREE_HPP
#define BINARY_SEARCH_TREE_HPP

#include "IBinaryTree.hpp"
#include "../Pointers/UniquePtr.hpp"
#include "../BaseSequences/ISequence.hpp"


template <class T> 
class BinarySearchTree : public IBinaryTree<T> {
private:
    struct Node : IBinaryTree<T>::INode { 
        T item; 

        UniquePtr<Node> left; 
        UniquePtr<Node> right; 

        Node(const T& item);
        Node(const Node& other);

        /* Получение значения */
        const T& GetItem() const override; 

        /* Получение потомков */
        const Node* GetLeft()  const override; 
        const Node* GetRight() const override;
    };
    
    UniquePtr<Node> root; 
    int count = 0; // текущее количество узлов дерева

    /* Вспомогательные рекурсивные операции */
    bool InsertNode(UniquePtr<Node>& node, const T& item);    // "Продолжить вставку с конкретной ветки"
    bool RemoveNode(UniquePtr<Node>& node, const T& item);    // И находит узел, и получает доступ к указателю, который нужно изменить
    UniquePtr<Node> ExtractMin(UniquePtr<Node>& node);        // Извлечение минимального узла

    Node* FindNode(const T& item) const; // Для изменяющегося дерева (в Dictionary)

    int CountNodes(const Node* node) const;
    
public: 

    /* Конструктор */
    BinarySearchTree() = default;
    BinarySearchTree(const T& item); 
    BinarySearchTree(const ISequence<T>& items);

    /* Копирование */
    BinarySearchTree(const BinarySearchTree<T>& other);
    BinarySearchTree<T>& operator=(const BinarySearchTree<T>& other);

    /* Перемещение */
    BinarySearchTree(BinarySearchTree<T>&& other)               noexcept;
    BinarySearchTree<T>& operator=(BinarySearchTree<T>&& other) noexcept;

    /* Операции */
    bool Insert(const T& item) override;
    bool Remove(const T& item) override;
    
    int GetCount() const override;
    
    const T* Find(const T& item) const override;
    T*       Find(const T& item);

    /* Извлечение поддерева */
    UniquePtr<IBinaryTree<T>> ExtractSubtree(const T& item) const override;

    /* Итераторы для обхода */
    UniquePtr<Iterator<T>> GetIterator(TraversalOrder order) const override;

    /* Общие методы для контракта */
    /* Количество вершин и ребер */
    int GetVertexCount() const override;
    int GetEdgeCount()   const override;

    /* Проверка существования вершины и ребра */
    bool ContainsVertex(const T& vertex)          const override;
    bool ContainsEdge(const T& from, const T& to) const override;

    /* Получение соседей и предшественников */
    DynamicArray<T> GetNeighbors(const T& vertex)    const override;
    DynamicArray<T> GetPredecessors(const T& vertex) const override;

    /* Количество входящих и исходящих дуг */
    int GetInDegree(const T& vertex)  const override;
    int GetOutDegree(const T& vertex) const override;

    /* Итераторы графа */
    UniquePtr<Iterator<T>> GetVertexIterator()     const override;
    UniquePtr<Iterator<Edge<T>>> GetEdgeIterator() const override;

};


#include "../../sources/Trees/BinarySearchTree.tpp"

#endif /* BINARY_SEARCH_TREE_HPP */
