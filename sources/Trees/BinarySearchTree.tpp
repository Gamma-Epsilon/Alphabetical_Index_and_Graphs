#ifndef BINARY_SEARCH_TREE_TPP
#define BINARY_SEARCH_TREE_TPP

#include <utility>

#include "../../headers/Trees/BinarySearchTree.hpp"

#include "../../headers/Iterators/TreeIterators/DFSTreeIterator.hpp"
#include "../../headers/Iterators/TreeIterators/BFSTreeIterator.hpp"
#include "../../headers/Iterators/EdgeIterator.hpp"

#include "../../headers/BaseSequences/DynamicArray.hpp"
#include "../../headers/Exceptions.hpp"


/* Конструктор узла */
template <class T> 
BinarySearchTree<T>::Node::Node(const T& item) : item(item) {}

/* Рекурсивное копирование узла и его потомков */
template <class T>
BinarySearchTree<T>::Node::Node(const Node& other)
    : item(other.item),
      left(other.left ? new Node(*other.left) : nullptr),
      right(other.right ? new Node(*other.right) : nullptr) {}

/* Получение значения узла */
template <class T>
const T& BinarySearchTree<T>::Node::GetItem() const {
    return item;
}

/* Получение левого потомка */
template <class T>
const typename BinarySearchTree<T>::Node* BinarySearchTree<T>::Node::GetLeft() const {
    return left.get();
}

/* Получение правого потомка */
template <class T>
const typename BinarySearchTree<T>::Node* BinarySearchTree<T>::Node::GetRight() const {
    return right.get();
}


/* Конструкторы дерева */
template <class T>
BinarySearchTree<T>::BinarySearchTree(const T& item) : root(new Node(item)), count(1) {}

template <class T> 
BinarySearchTree<T>::BinarySearchTree(const ISequence<T>& items) {
    UniquePtr<Iterator<T>> iterator = items.GetIterator(); 

    while(iterator->HasNext()) {
        Insert(iterator->Next());
    }
}


/* Копирование */
template <class T>
BinarySearchTree<T>::BinarySearchTree(const BinarySearchTree<T>& other) : root(other.root ? new Node(*other.root) : nullptr), count(other.count) {}

template <class T>
BinarySearchTree<T>& BinarySearchTree<T>::operator=(const BinarySearchTree<T>& other) {
    if(this != &other) {
        root.reset(other.root ? new Node(*other.root) : nullptr);
        count = other.count;
    }

    return *this;
}


/* Перемещение */
template <class T>
BinarySearchTree<T>::BinarySearchTree(BinarySearchTree<T>&& other) noexcept : root(std::move(other.root)), count(other.count) {
    other.count = 0;
}

template <class T>
BinarySearchTree<T>& BinarySearchTree<T>::operator=(BinarySearchTree<T>&& other) noexcept {
    if(this != &other) {
        root  = std::move(other.root);
        count = other.count;
        other.count = 0;
    }

    return *this;
}


/* Операции */
template <class T>
int BinarySearchTree<T>::GetCount() const {
    return count;
}

template <class T>
typename BinarySearchTree<T>::Node* BinarySearchTree<T>::FindNode(const T& item) const {
    Node* node = root.get();

    while(node != nullptr) {
        if(item < node->item) {
            node = node->left.get();
        } else if(node->item < item) {
            node = node->right.get();
        } else {
            return node;
        }
    }

    return nullptr;
}

/* Изменяемая и неизменяемая версии */
template <class T>
T* BinarySearchTree<T>::Find(const T& item) {
    Node* node = FindNode(item);
    return node == nullptr ? nullptr : &node->item;
}

template <class T>
const T* BinarySearchTree<T>::Find(const T& item) const {
    const Node* node = FindNode(item);
    return node == nullptr ? nullptr : &node->item;
}

template <class T>
bool BinarySearchTree<T>::Insert(const T& item) {
    if(!InsertNode(root, item)) return false;

    count++;
    return true;
}

template <class T>
bool BinarySearchTree<T>::Remove(const T& item) {
    if(!RemoveNode(root, item)) return false; 

    count--; 
    return true;
}


/* Операции с поддеревом (для рекурсии) */
template <class T> 
bool BinarySearchTree<T>::InsertNode(UniquePtr<Node>& node, const T& item) {
    if(!node) {
        node.reset(new Node(item));
        return true;
    }

    if(item < node->item) return InsertNode(node->left, item);
    if(node->item < item) return InsertNode(node->right, item);

    return false;
}

/* Рекурсивное удаление элемента */
template <class T>
bool BinarySearchTree<T>::RemoveNode(UniquePtr<Node>& node, const T& item) {
    if(!node) return false;

    if(item < node->item) return RemoveNode(node->left, item);
    if(node->item < item) return RemoveNode(node->right, item);

    UniquePtr<Node> removed = std::move(node);

    /* Нет левого потомка */
    if(!removed->left) {
        node = std::move(removed->right);
    }

    /* Нет правого потомка */
    else if(!removed->right) {
        node = std::move(removed->left);
    }

    /* Есть оба потомка */
    else {
        UniquePtr<Node> successor = ExtractMin(removed->right);

        successor->left  = std::move(removed->left);
        successor->right = std::move(removed->right);

        node = std::move(successor);
    }

    return true;
}

/* Извлечение минимального узла поддерева */
template <class T>
UniquePtr<typename BinarySearchTree<T>::Node> BinarySearchTree<T>::ExtractMin(UniquePtr<Node>& node) {
    if(node->left) return ExtractMin(node->left);

    UniquePtr<Node> minimum = std::move(node);
    node = std::move(minimum->right);

    return minimum;
}


/* Возвращаем копию поддерева BST */
template <class T> 
UniquePtr<IBinaryTree<T>> BinarySearchTree<T>::ExtractSubtree(const T& item) const {
    UniquePtr<BinarySearchTree<T>> result(new BinarySearchTree<T>());
    
    const Node* node = FindNode(item); 
    if(node == nullptr) throw InvalidArgument("ExtractSubtree - root value not found");

    result->root.reset(new Node(*node));
    result->count = CountNodes(node); ;

    return UniquePtr<IBinaryTree<T>>(result.release());
}

/* Считает узлы поддерева */
template <class T>
int BinarySearchTree<T>::CountNodes(const Node* node) const {
    if(node == nullptr) return 0;
    return 1 + CountNodes(node->left.get()) + CountNodes(node->right.get());
}

/* Выбирает итератор для заданного обхода */
template <class T> 
UniquePtr<Iterator<T>> BinarySearchTree<T>::GetIterator(TraversalOrder order) const {
    if(order == TraversalOrder::LevelOrder) return UniquePtr<Iterator<T>>(new BFSTreeIterator<T>(root.get()));
    
    return UniquePtr<Iterator<T>>(new DFSTreeIterator<T>(root.get(), order));
}


/* Реализация методов общего интерфейса */
/* Количество вершин */
template <class T>
int BinarySearchTree<T>::GetVertexCount() const {
    return GetCount();
}

/* Количество рёбер */
template <class T>
int BinarySearchTree<T>::GetEdgeCount() const {
    return count > 0 ? count - 1 : 0;
}

/* Проверка наличия вершины */
template <class T>
bool BinarySearchTree<T>::ContainsVertex(const T& vertex) const {
    return FindNode(vertex) != nullptr;
}

/* Проверка наличия дуги от родителя к непосредственному потомку */
template <class T>
bool BinarySearchTree<T>::ContainsEdge(const T& from, const T& to) const {
    const Node* parent = FindNode(from);
    if(!parent) return false;

    const Node* child = to < from ? parent->GetLeft() : parent->GetRight();

    /* Если ребро сущ-ет, то возвращаем */
    return child && !(to < child->item) && !(child->item < to);
}

/* Получение соседей вершины */
template <class T>
DynamicArray<T> BinarySearchTree<T>::GetNeighbors(const T& vertex) const {
    const Node* node = FindNode(vertex);
    if(!node) throw VertexDoesNotExist("BinarySearchTree::GetNeighbors - vertex is absent");

    DynamicArray<T> result;

    /* Добавление потомков слева направо */
    if(node->left)  result.Append(node->left->item);
    if(node->right) result.Append(node->right->item);

    return result;
}

/* Получение предшественника вершины */
template <class T>
DynamicArray<T> BinarySearchTree<T>::GetPredecessors(const T& vertex) const {
    const Node* node   = root.get();
    const Node* parent = nullptr;

    /* При спуске по дереву запоминаем предыдущий узел */
    while(node) {
        if(vertex < node->item) {
            parent = node;
            node   = node->left.get();
        } else if(node->item < vertex) {
            parent = node;
            node   = node->right.get();
        } else {
            break;
        }
    }

    if(!node) throw VertexDoesNotExist("BinarySearchTree::GetPredecessors - vertex is absent");

    DynamicArray<T> result;
    if(parent) result.Append(parent->item);

    return result;
}

/* Количество входящих дуг */
template <class T>
int BinarySearchTree<T>::GetInDegree(const T& vertex) const {
    const Node* node = FindNode(vertex);
    if(!node) throw VertexDoesNotExist("BinarySearchTree::GetInDegree - vertex is absent");

    return node == root.get() ? 0 : 1;
}

/* Количество исходящих дуг */
template <class T>
int BinarySearchTree<T>::GetOutDegree(const T& vertex) const {
    const Node* node = FindNode(vertex);
    if(!node) throw VertexDoesNotExist("BinarySearchTree::GetOutDegree - vertex is absent");

    return (node->GetLeft() != nullptr) + (node->GetRight() != nullptr);
}

/* Получение итератора по вершинам */
template <class T>
UniquePtr<Iterator<T>> BinarySearchTree<T>::GetVertexIterator() const {
    return GetIterator(TraversalOrder::LeftRootRight);
}

/* Получение итератора по ребрам */
template <class T>
UniquePtr<Iterator<Edge<T>>> BinarySearchTree<T>::GetEdgeIterator() const {
    return UniquePtr<Iterator<Edge<T>>>(new EdgeIterator<T>(*this, true));
}

#endif /* BINARY_SEARCH_TREE_TPP */
