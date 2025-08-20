#ifndef BINARY_TREE_SERIALIZATION_H
#define BINARY_TREE_SERIALIZATION_H

#include "binary_tree.h"
#include <sstream>
#include <stack>
#include <queue>
#include <stdexcept>
#include <cctype>

template <typename T>
std::string BinaryTree<T>::serialize(const std::string& format) const 
{
    std::stringstream ss;
    
    std::string clean_format;
    for (char c : format) 
    {
        if (toupper(c) == 'К' || toupper(c) == 'K') clean_format += 'K';
        else if (toupper(c) == 'Л' || toupper(c) == 'L') clean_format += 'L';
        else if (toupper(c) == 'П' || toupper(c) == 'P' || toupper(c) == 'R') clean_format += 'P';
    }

    if (clean_format == "KLP") 
    {
        traversePreOrder([&ss](const T& value) { ss << value << " "; });
    } 
    else if (clean_format == "KPL") 
    {
        if (root) {
            std::stack<Node<T>*> stack;
            stack.push(root);
            while (!stack.empty()) 
            {
                Node<T>* current = stack.top();
                stack.pop();
                ss << current->data << " ";
                if (current->right) stack.push(current->right);
                if (current->left) stack.push(current->left);
            }
        }
    }
    else if (clean_format == "LPK") 
    {
        traversePostOrder([&ss](const T& value) { ss << value << " "; });
    }
    else if (clean_format == "LKP") 
    {
        traverseInOrder([&ss](const T& value) { ss << value << " "; });
    }
    else if (clean_format == "PLK") 
    {
        if (root) 
        {
            std::stack<Node<T>*> stack1, stack2;
            stack1.push(root);
            while (!stack1.empty()) 
            {
                Node<T>* current = stack1.top();
                stack1.pop();
                stack2.push(current);
                if (current->left) stack1.push(current->left);
                if (current->right) stack1.push(current->right);
            }
            while (!stack2.empty()) 
            {
                ss << stack2.top()->data << " ";
                stack2.pop();
            }
        }
    }
    else if (clean_format == "PKL") 
    {
        if (root) 
        {
            std::stack<Node<T>*> stack;
            Node<T>* current = root;
            while (current || !stack.empty()) 
            {
                while (current) 
                {
                    stack.push(current);
                    current = current->right;
                }
                current = stack.top();
                stack.pop();
                ss << current->data << " ";
                current = current->left;
            }
        }
    }
    else {
        std::stack<Node<T>*> nodeStack;
        std::stack<char> actionStack;
        
        if (root) nodeStack.push(root);
        actionStack.push('E');
        
        for (auto it = clean_format.rbegin(); it != clean_format.rend(); ++it) 
        {
            actionStack.push(*it);
        }
        
        while (!nodeStack.empty() && !actionStack.empty()) 
        {
            char action = actionStack.top();
            actionStack.pop();
            
            if (action == 'E') break;
            
            Node<T>* current = nodeStack.top();
            nodeStack.pop();
            
            if (action == 'K') 
            {
                ss << current->data << " ";
            } 
            else if (action == 'L' && current->left) 
            {
                nodeStack.push(current->left);
            } 
            else if (action == 'P' && current->right) 
            {
                nodeStack.push(current->right);
            }
            
            if ((action == 'L' && current->right) || (action == 'P' && current->left)) 
            {
                actionStack.push(action);
                nodeStack.push(current);
            }
        }
    }
    
    return ss.str();
}

template <typename T>
void BinaryTree<T>::deserialize(const std::string& str, const std::string& format) 
{
    clear();
    std::istringstream iss(str);
    T value;
    
    std::string clean_format;
    for (char c : format) 
    {
        if (toupper(c) == 'К' || toupper(c) == 'K') clean_format += 'K';
        else if (toupper(c) == 'Л' || toupper(c) == 'L') clean_format += 'L';
        else if (toupper(c) == 'П' || toupper(c) == 'P' || toupper(c) == 'R') clean_format += 'P';
    }

    if (clean_format == "KLP" || clean_format == "KPL" ||  clean_format == "LPK" || clean_format == "LKP" || clean_format == "PLK" || clean_format == "PKL") 
        {
        while (iss >> value) 
        {
            insert(value);
        }
        return;
    }
    
    std::stack<Node<T>**> nodeStack;
    nodeStack.push(&root);
    
    std::stack<char> actionStack;
    
    for (auto it = clean_format.rbegin(); it != clean_format.rend(); it++) 
    {
        actionStack.push(*it);
    }
    
    while (iss >> value && !actionStack.empty()) 
    {
        char action = actionStack.top();
        actionStack.pop();
        
        Node<T>** current = nodeStack.top();
        nodeStack.pop();
        
        if (action == 'K') 
        {
            *current = new Node<T>(value);
        } 
        else if (action == 'L') 
        {
            nodeStack.push(&((*current)->right));
            nodeStack.push(&((*current)->left));
            actionStack.push('P');
            actionStack.push('L');
            actionStack.push('K');
        }
    }
}

template <typename T>
Node<T>* BinaryTree<T>::findNodeByPath(const std::string& path) const 
{
    Node<T>* current = root;
    for (char c : path) 
    {
        if (current == nullptr) return nullptr;
        if (c == 'L' || c == 'l') 
        {
            current = current->left;
        } 
        else if (c == 'R' || c == 'r' || c == 'P' || c == 'p') {
            current = current->right;
        } 
        else 
        {
            return nullptr;
        }
    }
    return current;
}

template <typename T>
Node<T>* BinaryTree<T>::findNodeByRelativePath(Node<T>* start, const std::string& path) const 
{
    if (start == nullptr) return nullptr;
    
    Node<T>* current = start;
    for (char c : path) 
    {
        if (current == nullptr) return nullptr;
        if (c == 'L' || c == 'l') 
        {
            current = current->left;
        } 
        else if (c == 'R' || c == 'r' || c == 'P' || c == 'p') 
        {
            current = current->right;
        } 
        else 
        {
            return nullptr;
        }
    }
    return current;
}

#endif