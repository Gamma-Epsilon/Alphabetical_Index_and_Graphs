#ifndef AVL_TREE_TPP
#define AVL_TREE_TPP

#include <algorithm> // Для std::max (высота узла)
#include <utility>   // Для std::move


#include "../../headers/Trees/AvlTree.hpp"

#include "../../headers/Iterators/TreeIterators/DFSTreeIterator.hpp"
#include "../../headers/Iterators/TreeIterators/BFSTreeIterator.hpp"
#include "../../headers/Iterators/EdgeIterator.hpp"

#include "../../headers/Exceptions.hpp"


/* Конструктор узла */
template <class T>
AvlTree<T>::Node::Node(const T& item) : item(item) {}

/* Рекурсивное копирование узла и его потомков */
template <class T>
AvlTree<T>::Node::Node(const Node& other)
    : item(other.item),
      left(other.left ? new Node(*other.left) : nullptr),
      right(other.right ? new Node(*other.right) : nullptr),
      height(other.height) {}

/* Получение значения узла */
template <class T>
const T& AvlTree<T>::Node::GetItem() const {
    return item;
}

/* Получение левого потомка */
template <class T>
const typename AvlTree<T>::Node* AvlTree<T>::Node::GetLeft() const {
    return left.get();
}

/* Получение правого потомка */
template <class T>
const typename AvlTree<T>::Node* AvlTree<T>::Node::GetRight() const {
    return right.get();
}


/* Создание дерева с одним узлом */
template <class T> 
AvlTree<T>::AvlTree(const T& item) : root(new Node(item)), count(1) {}

/* Создание на основе пос-ти */
template <class T>
AvlTree<T>::AvlTree(const ISequence<T>& items) {
    UniquePtr<Iterator<T>> iterator = items.GetIterator();

    while(iterator->HasNext()) Insert(iterator->Next());
}


/* Копирование */
template <class T>
AvlTree<T>::AvlTree(const AvlTree<T>& other) : root(other.root ? new Node(*other.root) : nullptr), count(other.count) {}

template <class T>
AvlTree<T>& AvlTree<T>::operator=(const AvlTree<T>& other) {
    if(this != &other) {
        root.reset(other.root ? new Node(*other.root) : nullptr);
        count = other.count;
    }

    return *this;
}


/* Перемещение */
template <class T>
AvlTree<T>::AvlTree(AvlTree<T>&& other) noexcept : root(std::move(other.root)), count(other.count) {
    other.count = 0;
}

template <class T>
AvlTree<T>& AvlTree<T>::operator=(AvlTree<T>&& other) noexcept {
    if(this != &other) {
        root = std::move(other.root);
        count = other.count;
        other.count = 0;
    }

    return *this;
}


/* Рекурсивная вставка с балансировкой */
template <class T>
bool AvlTree<T>::InsertNode(UniquePtr<Node>& node, const T& item) {
    if(!node) {
        node.reset(new Node(item));
        return true;
    }

    bool inserted;

    if(item < node->item) inserted = InsertNode(node->left, item);
    else if(node->item < item) inserted = InsertNode(node->right, item);
    else return false;

    if(inserted) Rebalance(node);

    return inserted;
}


/* Рекурсивное удаление с балансировкой */
template <class T>
bool AvlTree<T>::RemoveNode(UniquePtr<Node>& node, const T& item) {
    if(!node) return false;

    if(item < node->item) {
        if(!RemoveNode(node->left, item)) return false;
    } else if(node->item < item) {
        if(!RemoveNode(node->right, item)) return false;
    } else {
        UniquePtr<Node> removed = std::move(node);

        if(!removed->left) {
            node = std::move(removed->right);
        } else if(!removed->right) {
            node = std::move(removed->left);
        } else {
            UniquePtr<Node> successor = ExtractMin(removed->right);

            successor->left  = std::move(removed->left);
            successor->right = std::move(removed->right);

            node = std::move(successor);
        }
    }

    if(node) Rebalance(node);

    return true;
}


/* Извлечение минимального узла с балансировкой */
template <class T>
UniquePtr<typename AvlTree<T>::Node> AvlTree<T>::ExtractMin(UniquePtr<Node>& node) {
    if(node->left) {
        UniquePtr<Node> minimum = ExtractMin(node->left);

        Rebalance(node);

        return minimum;
    }

    UniquePtr<Node> minimum = std::move(node);
    node = std::move(minimum->right);

    return minimum;
}


/* Получение количества элементов */
template <class T>
int AvlTree<T>::GetCount() const {
    return count;
}

/* Поиск узла по значению */
template <class T>
typename AvlTree<T>::Node* AvlTree<T>::FindNode(const T& item) const {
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

/* Поиск элемента с возможностью изменения */
template <class T>
T* AvlTree<T>::Find(const T& item) {
    Node* node = FindNode(item);
    return node == nullptr ? nullptr : &node->item;
}

/* Поиск элемента без возможности изменения */
template <class T>
const T* AvlTree<T>::Find(const T& item) const {
    const Node* node = FindNode(item);
    return node == nullptr ? nullptr : &node->item;
}

/* Вставка элемента */
template <class T>
bool AvlTree<T>::Insert(const T& item) {
    if(!InsertNode(root, item)) return false;

    count++;
    return true;
}

/* Удаление элемента */
template <class T>
bool AvlTree<T>::Remove(const T& item) {
    if(!RemoveNode(root, item)) return false;

    count--;
    return true;
}

/* Подсчёт количества узлов поддерева */
template <class T>
int AvlTree<T>::CountNodes(const Node* node) const {
    if(node == nullptr) return 0;

    return 1 + CountNodes(node->left.get()) + CountNodes(node->right.get());
}


/* Получение высоты узла */
template <class T> 
int AvlTree<T>::GetHeight(const Node* node) const {
    return node == nullptr ? 0 : node->height;
}

/* Пересчет высоты по высотам потомков */
template <class T> 
void AvlTree<T>::UpdateHeight(Node& node) {
    node.height = 1 + std::max(GetHeight(node.left.get()), GetHeight(node.right.get()));
}

/* Баланс-фактор */
template <class T> 
int AvlTree<T>::GetBalance(const Node& node) const {
    return GetHeight(node.left.get()) - GetHeight(node.right.get());
}

/* Подъем правого потомка на место корня поддерева (левый поворот) */
template <class T> 
void AvlTree<T>::RotateLeft(UniquePtr<Node>& node) {
    UniquePtr<Node> newRoot = std::move(node->right);

    node->right = std::move(newRoot->left);
    UpdateHeight(*node);

    newRoot->left = std::move(node); 
    UpdateHeight(*newRoot);

    node = std::move(newRoot);
}

/* Подъем левого потомка на место корня поддерева (правый поворот) */
template <class T> 
void AvlTree<T>::RotateRight(UniquePtr<Node>& node) {
    UniquePtr<Node> newRoot = std::move(node->left);

    node->left = std::move(newRoot->right);
    UpdateHeight(*node);

    newRoot->right = std::move(node);
    UpdateHeight(*newRoot);

    node = std::move(newRoot);
}

/* Восстановление баланса */
template <class T> 
void AvlTree<T>::Rebalance(UniquePtr<Node>& node) {
    UpdateHeight(*node); 
    int balanceFactor = GetBalance(*node); 

    if(balanceFactor > 1) {
        
        /* Сначала выпрямляем изгиб левой ветки, если он есть */
        if(GetBalance(*node->left) < 0) RotateLeft(node->left);
        RotateRight(node);
    }else if(balanceFactor < -1) {

        /* Сначала выпрялем изгиб правой ветки, если он есть */
        if(GetBalance(*node->right) > 0) RotateRight(node->right);
        RotateLeft(node);
    }
}

/* Возвращает копию поддерева AVL */
template <class T>
UniquePtr<IBinaryTree<T>> AvlTree<T>::ExtractSubtree(const T& item) const {
    UniquePtr<AvlTree<T>> result(new AvlTree<T>());
    
    const Node* node = FindNode(item); 
    if(node == nullptr) throw InvalidArgument("ExtractSubtree - root value not found");

    result->root.reset(new Node(*node));
    result->count = CountNodes(node); ;

    return UniquePtr<IBinaryTree<T>>(result.release());
}


/* Выбирает итератор для заданного обхода */
template <class T>
UniquePtr<Iterator<T>> AvlTree<T>::GetIterator(TraversalOrder order) const {
    if(order == TraversalOrder::LevelOrder) return UniquePtr<Iterator<T>>(new BFSTreeIterator<T>(root.get()));

    return UniquePtr<Iterator<T>>(new DFSTreeIterator<T>(root.get(), order));
}


/* Реализация методов общего интерфейса */
/* Количество вершин */
template <class T>
int AvlTree<T>::GetVertexCount() const {
    return GetCount();
}

/* Количество рёбер */
template <class T>
int AvlTree<T>::GetEdgeCount() const {
    return count > 0 ? count - 1 : 0;
}

/* Проверка наличия вершины */
template <class T>
bool AvlTree<T>::ContainsVertex(const T& vertex) const {
    return FindNode(vertex) != nullptr;
}

/* Проверка наличия дуги от родителя к непосредственному потомку */
template <class T>
bool AvlTree<T>::ContainsEdge(const T& from, const T& to) const {
    const Node* parent = FindNode(from);
    if(!parent) return false;

    const Node* child = to < from ? parent->GetLeft() : parent->GetRight();

    return child && !(to < child->item) && !(child->item < to);
}

/* Получение соседей вершины */
template <class T>
DynamicArray<T> AvlTree<T>::GetNeighbors(const T& vertex) const {
    const Node* node = FindNode(vertex);
    if(!node) throw VertexDoesNotExist("AvlTree::GetNeighbors - vertex is absent");

    DynamicArray<T> result;

    /* Добавление потомков слева направо */
    if(node->left)  result.Append(node->left->item);
    if(node->right) result.Append(node->right->item);

    return result;
}

/* Получение предшественника вершины */
template <class T>
DynamicArray<T> AvlTree<T>::GetPredecessors(const T& vertex) const {
    const Node* node   = root.get();
    const Node* parent = nullptr;

    /* При спуске по дереву запоминаем предыдущий узел */
    while(node) {
        if(vertex < node->item) {
            parent = node;
            node = node->left.get();
        } else if(node->item < vertex) {
            parent = node;
            node = node->right.get();
        } else {
            break;
        }
    }

    if(!node) throw VertexDoesNotExist("AvlTree::GetPredecessors - vertex is absent");

    /* У корня нет родителя */
    DynamicArray<T> result;
    if(parent) result.Append(parent->item);

    return result;
}

/* Количество входящих дуг */
template <class T>
int AvlTree<T>::GetInDegree(const T& vertex) const {
    const Node* node = FindNode(vertex);
    if(!node) throw VertexDoesNotExist("AvlTree::GetInDegree - vertex is absent");

    return node == root.get() ? 0 : 1;
}

/* Количество исходящих дуг */
template <class T>
int AvlTree<T>::GetOutDegree(const T& vertex) const {
    const Node* node = FindNode(vertex);
    if(!node) throw VertexDoesNotExist("AvlTree::GetOutDegree - vertex is absent");

    return (node->GetLeft() != nullptr) + (node->GetRight() != nullptr);
}

/* Получение итератора по вершинам */
template <class T>
UniquePtr<Iterator<T>> AvlTree<T>::GetVertexIterator() const {
    return GetIterator(TraversalOrder::LeftRootRight);
}

/* Получение итератора по ребрам */
template <class T>
UniquePtr<Iterator<Edge<T>>> AvlTree<T>::GetEdgeIterator() const {
    return UniquePtr<Iterator<Edge<T>>>(new EdgeIterator<T>(*this, true));
}


#endif /* AVL_TREE_TPP */
