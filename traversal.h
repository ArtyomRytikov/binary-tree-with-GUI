#ifndef BINARY_TREE_TRAVERSAL_H
#define BINARY_TREE_TRAVERSAL_H

#include "binary_tree.h"
#include <stack>

template <typename T>
template <typename Func>
void BinaryTree<T>::traverseInOrder(Func func) const 
{
    std::stack<Node<T>*> stack;
    Node<T>* current = root;
    
    while (current != nullptr || !stack.empty()) 
    {
        while (current != nullptr) 
        {
            stack.push(current);
            current = current->left;
        }
        
        current = stack.top();
        stack.pop();
        func(current->data);
        
        current = current->right;
    }
}

template <typename T>
template <typename Func>
void BinaryTree<T>::traversePreOrder(Func func) const 
{
    if (root == nullptr) return;
    
    std::stack<Node<T>*> stack;
    stack.push(root);
    
    while (!stack.empty()) 
    {
        Node<T>* current = stack.top();
        stack.pop();
        
        func(current->data);
        
        if (current->right != nullptr) stack.push(current->right);
        if (current->left != nullptr) stack.push(current->left);
    }
}

template <typename T>
template <typename Func>
void BinaryTree<T>::traversePostOrder(Func func) const 
{
    if (root == nullptr) return;
    
    std::stack<Node<T>*> stack1, stack2;
    stack1.push(root);
    
    while (!stack1.empty()) 
    {
        Node<T>* current = stack1.top();
        stack1.pop();
        stack2.push(current);
        
        if (current->left != nullptr) stack1.push(current->left);
        if (current->right != nullptr) stack1.push(current->right);
    }
    
    while (!stack2.empty()) 
    {
        func(stack2.top()->data);
        stack2.pop();
    }
}

#endif