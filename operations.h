#ifndef BINARY_TREE_OPERATIONS_H
#define BINARY_TREE_OPERATIONS_H

#include "binary_tree.h"
#include <functional>
#include <queue>

//map - применяет функцию к каждому элементу и возвращает новое дерево

template <typename T>
BinaryTree<T> BinaryTree<T>::map(std::function<T(T)> func) const 
{
    BinaryTree<T> result;
    traversePreOrder([&result, &func](const T& value) 
    {
        result.insert(func(value));
    });
    return result;
}
//where - фильтрует элементы по условию и возвращает новое дерево

template <typename T>
BinaryTree<T> BinaryTree<T>::where(std::function<bool(T)> predicate) const 
{
    BinaryTree<T> result;
    traversePreOrder([&result, &predicate](const T& value) 
    {
        if (predicate(value)) 
        {
            result.insert(value);
        }
    });
    return result;
}
//reduce - выполняет свертку элементов дерева
template <typename T>
template <typename R>
R BinaryTree<T>::reduce(std::function<R(R, T)> func, R initial) const 
{
    R result = initial;
    traverseInOrder([&result, &func](const T& value) 
    {
        result = func(result, value);
    });
    return result;
}
//merge - объединяет два дерева
template <typename T>
void BinaryTree<T>::merge(const BinaryTree<T>& other) 
{
    other.traversePreOrder([this](const T& value) 
    {
        this->insert(value);
    });
}
//extractSubtree - извлекает поддерево с заданным корнем
template <typename T>
BinaryTree<T> BinaryTree<T>::extractSubtree(const T& value) const 
{
    BinaryTree<T> result;
    Node<T>* node = findNode(value);
    if (node != nullptr) 
    {
        result.root = copyTree(node);
    }
    return result;
}
//containsSubtree - проверяет наличие поддерева
template <typename T>
bool BinaryTree<T>::containsSubtree(const BinaryTree<T>& subtree) const 
{
    if (subtree.root == nullptr) return true;
    
    Node<T>* node = findNode(subtree.root->data);
    if (node == nullptr) return false;
    
    std::queue<Node<T>*> q1, q2;
    q1.push(node);
    q2.push(subtree.root);
    
    while (!q1.empty() && !q2.empty()) 
    {
        Node<T>* n1 = q1.front();
        Node<T>* n2 = q2.front();
        q1.pop();
        q2.pop();
        
        if (n1->data != n2->data) return false;
        
        if (n2->left != nullptr) 
        {
            if (n1->left == nullptr) return false;
            q1.push(n1->left);
            q2.push(n2->left);
        }
        
        if (n2->right != nullptr) 
        {
            if (n1->right == nullptr) return false;
            q1.push(n1->right);
            q2.push(n2->right);
        }
    }
    
    return q2.empty();
}
//findNode - ищет узел по значению
template <typename T>
Node<T>* BinaryTree<T>::findNode(const T& value) const 
{
    Node<T>* current = root;
    while (current != nullptr) 
    {
        if (current->data == value) return current;
        if (value < current->data) 
        {
            current = current->left;
        } 
        else 
        {
            current = current->right;
        }
    }
    return nullptr;
}

#endif