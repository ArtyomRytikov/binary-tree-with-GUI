#ifndef BINARY_TREE_BINARY_TREE_H
#define BINARY_TREE_BINARY_TREE_H

#include <iostream>
#include <stdexcept>
#include <functional>
#include <string>
#include <stack>
#include <queue>
#include <sstream>

template <typename T>
struct Node 
{
    T data;
    Node* left;
    Node* right;
    
    Node(const T& value) : data(value), left(nullptr), right(nullptr) {}
};

template <typename T>
class BinaryTree 
{
private:
    Node<T>* root;

    // Основные приватные методы
    Node<T>* insertRecursive(Node<T>* node, const T& value);
    Node<T>* removeRecursive(Node<T>* node, const T& value);
    Node<T>* findMin(Node<T>* node) const;
    bool containsRecursive(Node<T>* node, const T& value) const;
    void clearRecursive(Node<T>* node);
    Node<T>* copyTree(Node<T>* node) const;
    int height(Node<T>* node) const;
    void balanceTreeHelper(Node<T>** node);
    void storeInOrder(Node<T>* node, T* arr, int& index);
    Node<T>* buildBalancedTree(T* arr, int start, int end);
    
    // Методы для сериализации
    std::string preOrderString(Node<T>* node) const;
    std::string inOrderString(Node<T>* node) const;
    std::string postOrderString(Node<T>* node) const;
    std::string preOrderVariationString(Node<T>* node) const;
    std::string postOrderVariationString(Node<T>* node) const;
    std::string reverseInOrderString(Node<T>* node) const;
    std::string toString(const T& value) const;

public:
    BinaryTree() : root(nullptr) {}
    BinaryTree(const BinaryTree& other);
    BinaryTree& operator=(const BinaryTree& other);
    ~BinaryTree();

    // Основные операции
    void insert(const T& value);
    void remove(const T& value);
    bool contains(const T& value) const;
    bool isEmpty() const { return root == nullptr; }
    void clear();
    Node<T>* getRoot() const { return root; }

    // Балансировка
    void balance();

    // Обходы
    template <typename Func>
    void traversePreOrder(Func func) const;
    template <typename Func>
    void traverseInOrder(Func func) const;
    template <typename Func>
    void traversePostOrder(Func func) const;

    // Функциональные операции
    BinaryTree<T> map(std::function<T(T)> func) const;
    BinaryTree<T> where(std::function<bool(T)> predicate) const;
    template <typename R>
    R reduce(std::function<R(R, T)> func, R initial) const;

    // Дополнительные операции
    void merge(const BinaryTree<T>& other);
    BinaryTree<T> extractSubtree(const T& value) const;
    bool containsSubtree(const BinaryTree<T>& subtree) const;
    Node<T>* findNode(const T& value) const;
    void threadedTraversal() const;

    // Сериализация
    std::string serialize(const std::string& format = "KLP") const;
    void deserialize(const std::string& str, const std::string& format = "KLP");
    Node<T>* findNodeByPath(const std::string& path) const;
    Node<T>* findNodeByRelativePath(Node<T>* start, const std::string& path) const;
};

// Реализация методов BinaryTree

template <typename T>
BinaryTree<T>::BinaryTree(const BinaryTree& other) 
{
    root = copyTree(other.root);
}

template <typename T>
BinaryTree<T>& BinaryTree<T>::operator=(const BinaryTree& other) 
{
    if (this != &other) 
    {
        clear();
        root = copyTree(other.root);
    }
    return *this;
}

template <typename T>
BinaryTree<T>::~BinaryTree() 
{
    clear();
}

template <typename T>
Node<T>* BinaryTree<T>::insertRecursive(Node<T>* node, const T& value) 
{
    if (node == nullptr) 
    {
        return new Node<T>(value);
    }

    if (value < node->data) 
    {
        node->left = insertRecursive(node->left, value);
    } else if (node->data < value) 
    {
        node->right = insertRecursive(node->right, value);
    }

    return node;
}

template <typename T>
void BinaryTree<T>::insert(const T& value) 
{
    root = insertRecursive(root, value);
}

template <typename T>
Node<T>* BinaryTree<T>::removeRecursive(Node<T>* node, const T& value) 
{
    if (node == nullptr) return nullptr;

    if (value < node->data) 
    {
        node->left = removeRecursive(node->left, value);
    } 
    else if (node->data < value) 
    {
        node->right = removeRecursive(node->right, value);
    } 
    else 
    {
        if (node->left == nullptr) 
        {
            Node<T>* temp = node->right;
            delete node;
            return temp;
        } 
        else if (node->right == nullptr) 
        {
            Node<T>* temp = node->left;
            delete node;
            return temp;
        }

        Node<T>* temp = findMin(node->right);
        node->data = temp->data;
        node->right = removeRecursive(node->right, temp->data);
    }
    return node;
}

template <typename T>
void BinaryTree<T>::remove(const T& value) 
{
    root = removeRecursive(root, value);
}

template <typename T>
Node<T>* BinaryTree<T>::findMin(Node<T>* node) const 
{
    while (node != nullptr && node->left != nullptr) 
    {
        node = node->left;
    }
    return node;
}

template <typename T>
bool BinaryTree<T>::containsRecursive(Node<T>* node, const T& value) const 
{
    if (node == nullptr) return false;
    if (node->data == value) return true;
    if (value < node->data) return containsRecursive(node->left, value);
    return containsRecursive(node->right, value);
}

template <typename T>
bool BinaryTree<T>::contains(const T& value) const 
{
    return containsRecursive(root, value);
}

template <typename T>
void BinaryTree<T>::clearRecursive(Node<T>* node) 
{
    if (node != nullptr) 
    {
        clearRecursive(node->left);
        clearRecursive(node->right);
        delete node;
    }
}

template <typename T>
void BinaryTree<T>::clear() 
{
    clearRecursive(root);
    root = nullptr;
}

template <typename T>
Node<T>* BinaryTree<T>::copyTree(Node<T>* node) const 
{
    if (node == nullptr) return nullptr;
    Node<T>* newNode = new Node<T>(node->data);
    newNode->left = copyTree(node->left);
    newNode->right = copyTree(node->right);
    return newNode;
}

template <typename T>
int BinaryTree<T>::height(Node<T>* node) const 
{
    if (node == nullptr) return 0;
    return 1 + std::max(height(node->left), height(node->right));
}

template <typename T>
void BinaryTree<T>::balanceTreeHelper(Node<T>** node) 
{
    if (*node == nullptr) return;
    
    int size = 0;
    traverseInOrder([&size](const T&) { size++; });
    
    if (size == 0) return;
    
    T* arr = new T[size];
    int index = 0;
    storeInOrder(*node, arr, index);
    
    *node = buildBalancedTree(arr, 0, size - 1);
    delete[] arr;
}

template <typename T>
void BinaryTree<T>::storeInOrder(Node<T>* node, T* arr, int& index) 
{
    if (node == nullptr) return;
    storeInOrder(node->left, arr, index);
    arr[index++] = node->data;
    storeInOrder(node->right, arr, index);
}

template <typename T>
Node<T>* BinaryTree<T>::buildBalancedTree(T* arr, int start, int end) 
{
    if (start > end) return nullptr;
    
    int mid = (start + end) / 2;
    Node<T>* node = new Node<T>(arr[mid]);
    
    node->left = buildBalancedTree(arr, start, mid - 1);
    node->right = buildBalancedTree(arr, mid + 1, end);
    
    return node;
}

template <typename T>
void BinaryTree<T>::balance() 
{
    balanceTreeHelper(&root);
}

template <typename T>
template <typename Func>
void BinaryTree<T>::traversePreOrder(Func func) const 
{
    if (root == nullptr) return;
    
    std::stack<Node<T>*> stack;
    stack.push(root);
    
    while (!stack.empty()) {
        Node<T>* current = stack.top();
        stack.pop();
        
        func(current->data);
        
        if (current->right != nullptr) stack.push(current->right);
        if (current->left != nullptr) stack.push(current->left);
    }
}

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
void BinaryTree<T>::traversePostOrder(Func func) const 
{
    if (root == nullptr) return;
    
    std::stack<Node<T>*> stack;
    std::stack<Node<T>*> output;
    stack.push(root);
    
    while (!stack.empty()) 
    {
        Node<T>* current = stack.top();
        stack.pop();
        output.push(current);
        
        if (current->left != nullptr) stack.push(current->left);
        if (current->right != nullptr) stack.push(current->right);
    }
    
    while (!output.empty()) {
        func(output.top()->data);
        output.pop();
    }
}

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

template <typename T>
void BinaryTree<T>::merge(const BinaryTree<T>& other) 
{
    other.traversePreOrder([this](const T& value) 
    {
        this->insert(value);
    });
}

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

template <typename T>
void BinaryTree<T>::threadedTraversal() const 
{
    Node<T>* current = root;
    Node<T>* prev = nullptr;
    
    while (current != nullptr) 
    {
        if (current->left == nullptr) 
        {
            std::cout << current->data << " ";
            current = current->right;
        } 
        else 
        {
            prev = current->left;
            while (prev->right != nullptr && prev->right != current) 
            {
                prev = prev->right;
            }
            
            if (prev->right == nullptr) 
            {
                prev->right = current;
                current = current->left;
            } 
            else 
            {
                prev->right = nullptr;
                std::cout << current->data << " ";
                current = current->right;
            }
        }
    }
    std::cout << std::endl;
}

// Реализация методов сериализации

template <typename T>
std::string BinaryTree<T>::serialize(const std::string& format) const 
{
    if (format == "KLP") return preOrderString(root);
    if (format == "KPL") return preOrderVariationString(root);
    if (format == "LPK") return postOrderString(root);
    if (format == "LKP") return inOrderString(root);
    if (format == "PLK") return postOrderVariationString(root);
    if (format == "PKL") return reverseInOrderString(root);
    
    throw std::invalid_argument("Неизвестный формат сериализации:" + format);
}

template <typename T>
std::string BinaryTree<T>::preOrderString(Node<T>* node) const 
{
    if (!node) return "";
    return toString(node->data) + " " + preOrderString(node->left) + preOrderString(node->right);
}

template <typename T>
std::string BinaryTree<T>::inOrderString(Node<T>* node) const 
{
    if (!node) return "";
    return inOrderString(node->left) + toString(node->data) + " " + inOrderString(node->right);
}

template <typename T>
std::string BinaryTree<T>::postOrderString(Node<T>* node) const 
{
    if (!node) return "";
    return postOrderString(node->left) + postOrderString(node->right) + toString(node->data) + " ";
}

template <typename T>
std::string BinaryTree<T>::preOrderVariationString(Node<T>* node) const 
{
    if (!node) return "";
    return toString(node->data) + " " + preOrderVariationString(node->right) + preOrderVariationString(node->left);
}

template <typename T>
std::string BinaryTree<T>::postOrderVariationString(Node<T>* node) const 
{
    if (!node) return "";
    return postOrderVariationString(node->right) + postOrderVariationString(node->left) + toString(node->data) + " ";
}

template <typename T>
std::string BinaryTree<T>::reverseInOrderString(Node<T>* node) const 
{
    if (!node) return "";
    return reverseInOrderString(node->right) + toString(node->data) + " " + reverseInOrderString(node->left);
}

template <typename T>
std::string BinaryTree<T>::toString(const T& value) const 
{
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

#endif 