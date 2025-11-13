#pragma once
#include "AVLTree.hpp"


// === CONSTRUCTOR/DESTRUCTOR DEFINITION ===

template <typename T>
dastruc::AVL_Node<T>::AVL_Node(T value)
    : val(value)
    , height(1)
    , left(nullptr)
    , right(nullptr) {}

template <typename T>
dastruc::AVL_Node<T>::~AVL_Node()
{
    delete left;
    delete right;
}


template <typename T>
dastruc::AVL_Tree<T>::AVL_Tree(std::function<int(const T&, const T&)> compare)
    : compare(compare)
    , elements(0)
    , root(nullptr) {}

template <typename T>
dastruc::AVL_Tree<T>::AVL_Tree()
    : AVL_Tree(
        [](const T& val1, const T& val2)->int {
            int typeCastedVal1 = static_cast<int>(val1);
            int typeCastedVal2 = static_cast<int>(val2);

            if (typeCastedVal1 == typeCastedVal2) return 0;
            else if (typeCastedVal1 > typeCastedVal2) return 1;
            return -1;
        }
    ) {}

template <typename T>
dastruc::AVL_Tree<T>::~AVL_Tree()
{
    delete root;
}


// === RELEVANT OPERATIONS ===

template <typename T>
bool dastruc::AVL_Tree<T>::insert(const T val) { return recursiveInsert(root, val); }

template <typename T>
bool dastruc::AVL_Tree<T>::recursiveInsert(AVL_Node<T>*& node, const T& val)
{
    if (node == nullptr) {
        node = new AVL_Node<T>(val);
        elements++;
        return true;
    }

    bool elementWasAdded;

    // A recycled int variable
    // For now it will hold the result from comparing the value and the current node's value
    int temp = compare(val, node->val);

    if (temp < 0) elementWasAdded = recursiveInsert(node->left, val);
    else if (temp > 0) elementWasAdded = recursiveInsert(node->right, val);
    else return false;
    
    updateHeight(node);

    // Now it stores the balance factor of the current node
    temp = balanceFactor(node);

    if (temp > 1) {
        if (balanceFactor(node->left) < 0) leftRotate(node->left);
        rightRotate(node);
    }
    else if (temp < -1) {
        if (balanceFactor(node->right) > 0) rightRotate(node->right);
        leftRotate(node);
    }

    return elementWasAdded;
}

template <typename T>
void dastruc::AVL_Tree<T>::rightRotate(AVL_Node<T>*& node)
{   
    AVL_Node<T>* newRoot = node->left;

    node->left = newRoot->right;
    newRoot->right = node;

    updateHeight(node);
    updateHeight(newRoot);

    node = newRoot;
}

template <typename T>
void dastruc::AVL_Tree<T>::leftRotate(AVL_Node<T>*& node)
{
    AVL_Node<T>* newRoot = node->right;

    node->right = newRoot->left;
    newRoot->left = node;

    updateHeight(node);
    updateHeight(newRoot);

    node = newRoot;
}


template <typename T>
std::optional<T> dastruc::AVL_Tree<T>::get(const T val) { return recursiveGet(root, val); }

template <typename T>
std::optional<T> dastruc::AVL_Tree<T>::recursiveGet(AVL_Node<T>* const& node, const T& val)
{
    if (node == nullptr) return std::nullopt;

    int compareResult = compare(val, node->val);

    if (compareResult < 0) return recursiveGet(node->left, val);
    else if (compareResult > 0) return recursiveGet(node->right, val);
    return std::optional<T>{node->val};
}


template <typename T>
std::optional<T> dastruc::AVL_Tree<T>::remove(const T val) { return recursiveRemove(root, val); }

template <typename T>
std::optional<T> dastruc::AVL_Tree<T>::recursiveRemove(AVL_Node<T>*& node, const T& val)
{
    if (node == nullptr) return std::nullopt;

    std::optional<T> removedValue;

    int temp = compare(val, node->val);

    if (temp < 0) removedValue = recursiveRemove(node->left, val);
    else if (temp > 0) removedValue = recursiveRemove(node->right, val);
    else {
        removedValue = std::optional<T>{node->val};
        elements--;

        if (node->left == nullptr || node->right == nullptr) {
            AVL_Node<T>* child = node->left ? node->left : node->right;

            if (child == nullptr) {
                delete node;
                node = nullptr;
                return removedValue;
            } else {
                node->left = node->right = nullptr;
                delete node;
                node = child;
            }
        } else {
            AVL_Node<T>*& successor = nodeSuccessor(node);
            node->val = successor->val;
            recursiveRemove(successor, successor->val);
        }
    }

    updateHeight(node);

    temp = balanceFactor(node);

    if (temp > 1) {
        if (balanceFactor(node->left) < 0) leftRotate(node->left);
        rightRotate(node);
    }
    else if (temp < -1) {
        if (balanceFactor(node->right) > 0) rightRotate(node->right);
        leftRotate(node);
    }

    return removedValue;
}


template <typename T>
std::vector<T> dastruc::AVL_Tree<T>::preOrder()
{
    std::vector<T> vec;
    preOrderTraverse(root, vec);
    return vec;
}

template <typename T>
void dastruc::AVL_Tree<T>::preOrderTraverse(const AVL_Node<T>* node, std::vector<T>& vec)
{
    if (node == nullptr) return;

    vec.push_back(node->val);
    preOrderTraverse(node->left, vec);
    preOrderTraverse(node->right, vec);
}


template <typename T>
std::vector<T> dastruc::AVL_Tree<T>::inOrder()
{
    std::vector<T> vec;
    inOrderTraverse(root, vec);
    return vec;
}

template <typename T>
void dastruc::AVL_Tree<T>::inOrderTraverse(const AVL_Node<T>* node, std::vector<T>& vec)
{
    if (node == nullptr) return;

    inOrderTraverse(node->left, vec);
    vec.push_back(node->val);
    inOrderTraverse(node->right, vec);
}


template <typename T>
std::vector<T> dastruc::AVL_Tree<T>::postOrder()
{
    std::vector<T> vec;
    postOrderTraverse(root, vec);
    return vec;
}

template <typename T>
void dastruc::AVL_Tree<T>::postOrderTraverse(const AVL_Node<T>* node, std::vector<T>& vec)
{
    if (node == nullptr) return;

    postOrderTraverse(node->left, vec);
    postOrderTraverse(node->right, vec);
    vec.push_back(node->val);
}


// === HELPER METHOdastruc ===

template <typename T>
dastruc::AVL_Node<T>*& dastruc::AVL_Tree<T>::nodeSuccessor(AVL_Node<T> *current)
{
    if (current->right->left == nullptr) return current->right;
    current = current->right;

    while (current->left->left) current = current->left;
    
    return current->left;
}


template <typename T>
int dastruc::AVL_Tree<T>::balanceFactor(const AVL_Node<T> *const &node)
{
    return node ? height(node->left) - height(node->right) : 0;
}

template <typename T>
void dastruc::AVL_Tree<T>::updateHeight(AVL_Node<T> *const &node)
{
    node->height = 1 + std::max(height(node->left), height(node->right));
}

template <typename T>
std::uint8_t dastruc::AVL_Tree<T>::height(const AVL_Node<T> *const &node)
{
    return node ? node->height : 0;
}

template <typename T>
unsigned int dastruc::AVL_Tree<T>::size()
{
    return elements;
}


// === PRINT METHOD FOR DEBUGGING ===

template <typename T>
void dastruc::AVL_Tree<T>::printTree() { recursiveTreePrint(root, "ROOT "); }

template <typename T>
void dastruc::AVL_Tree<T>::recursiveTreePrint(const AVL_Node<T>* node, std::string prefix)
{
    if (node == nullptr) return;

    std::cout<<prefix<<"= "<<node->val<<std::endl;

    prefix.insert(0, "  ");
    recursiveTreePrint(node->left, prefix+"-> L ");
    recursiveTreePrint(node->right, prefix+"-> R ");
}