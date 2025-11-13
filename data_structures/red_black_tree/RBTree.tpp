#pragma once
#include "RBTree.hpp"


// === CONSTRUCTOR/DESTRUCTOR DEFINITION ===

template <typename T>
dastruc::RB_Node<T>::RB_Node(bool isRed, RB_Node<T> *parent, RB_Node<T> *left, RB_Node<T> *right)
    : parent(parent)
    , left(left)
    , right(right)
    , isRed(isRed) {}


template <typename T>
dastruc::RB_Tree<T>::RB_Tree(std::function<int(const T&, const T&)> compare)
    : root(NIL)
    , elements(0)
    , compare(compare) {}

template <typename T>
dastruc::RB_Tree<T>::RB_Tree()
    : RB_Tree(
        [](const T& val1, const T& val2)->int {
            int typeCastedVal1 = static_cast<int>(val1);
            int typeCastedVal2 = static_cast<int>(val2);

            if (typeCastedVal1 == typeCastedVal2) return 0;
            else if (typeCastedVal1 > typeCastedVal2) return 1;
            return -1;
        }
    ) {}


template <typename T>
dastruc::RB_Tree<T>::~RB_Tree() { recursiveTreeDestructor(root); }

template <typename T>
void dastruc::RB_Tree<T>::recursiveTreeDestructor(RB_Node<T> *node)
{
    if (node == NIL) return;
    recursiveTreeDestructor(node->left);
    recursiveTreeDestructor(node->right);
    delete node;
}


// === CONSTANTS ===

template <typename T>
dastruc::RB_Node<T> *dastruc::RB_Tree<T>::NIL = new dastruc::RB_Node<T>(false, nullptr, nullptr, nullptr);

// === RELEVANT OPERATIONS ===

template <typename T>
bool dastruc::RB_Tree<T>::insert(const T val)
{
    if (root == NIL) {
        root = new RB_Node<T>(false, nullptr, NIL, NIL);
        root->val = val;
        elements = 1;

        return true;
    }

    RB_Node<T> *parent;
    RB_Node<T> *current = root;
    int compareResult;

    while (current != NIL) {
        parent = current;
        compareResult = compare(val, current->val);

        if (compareResult < 0) current = current->left;
        else if (compareResult > 0) current = current->right;
        else return false;
    }

    if (compareResult < 0) {
        parent->left = new RB_Node<T>(true, parent, NIL, NIL);
        parent->left->val = val;
        fixInsert(parent->left);
    } else {
        parent->right = new RB_Node<T>(true, parent, NIL, NIL);
        parent->right->val = val;
        fixInsert(parent->right);
    }
    elements++;

    return true;
}

template <typename T>
void dastruc::RB_Tree<T>::fixInsert(RB_Node<T> *node)
{
    // Violations only occur when the parent is red
    while (node != root && node->parent->isRed) {
        RB_Node<T> *grandParent = node->parent->parent;

        // Parent is a left child
        if (node->parent == grandParent->left) {
            // CASE 1: Parent is red and uncle is red (Recolor)
            if (grandParent->right->isRed) {
                node->parent->isRed = false;
                grandParent->right->isRed = false;
                grandParent->isRed = true;

                node = grandParent;
            }
            // CASE 2: Parent is red and uncle is black (Rotate)
            else {
                if (node == node->parent->right) {
                    node = node->parent;
                    leftRotate(node);
                }

                rightRotate(grandParent);
                node->parent->isRed = grandParent->isRed;
                grandParent->isRed = true;
            }   
        }
        // Parent is a right child
        else {
            // CASE 1: Parent is red and uncle is red (Recolor)
            if (grandParent->left->isRed) {
                node->parent->isRed = false;
                grandParent->left->isRed = false;
                grandParent->isRed = true;

                node = grandParent;
            }
            // CASE 2: Parent is red and uncle is black (Rotate)
            else {
                if (node == node->parent->left) {
                    node = node->parent;
                    rightRotate(node);
                }

                leftRotate(grandParent);
                node->parent->isRed = grandParent->isRed;
                grandParent->isRed = true;
            }
        }
    }

    root->isRed = false;
}


template <typename T>
std::optional<T> dastruc::RB_Tree<T>::get(const T val)
{
    RB_Node<T> *node = root;

    while (node != NIL) {
        int compareResult = compare(val, node->val);

        if (compareResult < 0) node = node->left;
        else if (compareResult > 0) node = node->right;
        else return std::optional<T>{node->val};
    }

    return std::nullopt;
}


template <typename T>
std::optional<T> dastruc::RB_Tree<T>::remove(const T val)
{
    RB_Node<T> *node = root;
    
    while (node != NIL) {
        int compareResult = compare(val, node->val);

        if (compareResult < 0) node = node->left;
        else if (compareResult > 0) node = node->right;
        else break;
    }
    if (node == NIL) return std::nullopt;

    T removedVal = node->val;
    fixRemove(node);
    elements--;

    return std::optional<T>{removedVal};
}

template <typename T>
void dastruc::RB_Tree<T>::fixRemove(RB_Node<T> *node)
{
    RB_Node<T> *temp;

    do {
        // If node has two non-NIL children
        if (node->left != NIL && node->right != NIL) {
            temp = nodeSuccessor(node); // temp is the node successor of the node to delete
            node->val = temp->val;
            node = temp;
        }
        // If node either has one non-NIL child or two NIL children
        else {
            temp = node->left != NIL ? node->left : node->right; // temp is the child of node to delete
            
            if (temp == NIL) {
                // CASE 1: If node is red and it has NIL children
                if (node->isRed) deleteNode(node);
                // If node is black and has NIL children, double black occurs at deletion
                else fixDoubleBlack(node);
            }
            // If node is black and has one red child with NIL children
            else {
                node->val = temp->val;
                deleteNode(temp);
            }
            return;
        }
    } while (true);
}

template <typename T>
void dastruc::RB_Tree<T>::fixDoubleBlack(RB_Node<T> *node)
{
    do {
        if (node == root) return;

        RB_Node<T> *parent = node->parent;
        RB_Node<T> *sibling = node != parent->left ? parent->left : parent->right;

        // If sibling is RED
        if (sibling->isRed) {
            parent->isRed = true;
            sibling->isRed = false;
            if (node == parent->left) leftRotate(parent);
            else rightRotate(parent);
        }
        else if (sibling->left->isRed) {

            // Sibling is black. BOTH children are RED
            if (sibling->right->isRed) {
                sibling->isRed = parent->isRed;
                parent->isRed = false;
                sibling->left->isRed = sibling->right->isRed = false;

                if (node == parent->left) leftRotate(parent);
                else rightRotate(parent);
            }
            // Sibling is black. Only the LEFT child is red, it's NEAR the double black
            else if (node == parent->left) {
                sibling->isRed = true;
                sibling->left->isRed = false;
                rightRotate(sibling);
            }
            // Sibling is black. Only the LEFT child is RED, it's FAR from the double black
            else {
                sibling->isRed = parent->isRed;
                parent->isRed = false;
                sibling->left->isRed = false;
                leftRotate(parent);
                return;
            }
        }
        else if (sibling->right->isRed) {

            // Sibling is black. Only the RIGHT child is RED, it's NEAR the double black
            if (node == parent->right) {
                sibling->isRed = true;
                sibling->right->isRed = false;
                leftRotate(sibling);
            }
            // Sibling is black. Only the RIGHT child is RED, it's FAR from the double black
            else {
                sibling->isRed = parent->isRed;
                parent->isRed = false;
                sibling->right->isRed = false;
                rightRotate(parent);
                return;
            }
        }
        // If BLACK sibling with BLACK children
        else {
            sibling->isRed = true;
                
            if (node->left == NIL && node->right == NIL) 
                deleteNode(node);

            if (parent->isRed) {
                parent->isRed = false;
                return;
            }
            else node = parent;
        }
    } while (true);
}


template <typename T>
std::vector<T> dastruc::RB_Tree<T>::preOrder()
{
    std::vector<T> vec;
    preOrderTraverse(root, vec);
    return vec;
}
template <typename T>
void dastruc::RB_Tree<T>::preOrderTraverse(RB_Node<T> *node, std::vector<T> &vec)
{
    if (node == NIL) return;
    
    vec.push_back(node->val);
    preOrderTraverse(node->left, vec);
    preOrderTraverse(node->right, vec);
}


template <typename T>
std::vector<T> dastruc::RB_Tree<T>::inOrder()
{
    std::vector<T> vec;
    inOrderTraverse(root, vec);
    return vec;
}
template <typename T>
void dastruc::RB_Tree<T>::inOrderTraverse(RB_Node<T> *node, std::vector<T> &vec)
{
    if (node == NIL) return;

    inOrderTraverse(node->left, vec);
    vec.push_back(node->val);
    inOrderTraverse(node->right, vec);
}


template <typename T>
std::vector<T> dastruc::RB_Tree<T>::postOrder()
{
    std::vector<T> vec;
    postOrderTraverse(root, vec);
    return vec;
}
template <typename T>
void dastruc::RB_Tree<T>::postOrderTraverse(RB_Node<T> *node, std::vector<T> &vec)
{
    if (node == NIL) return;

    postOrderTraverse(node->left, vec);
    postOrderTraverse(node->right, vec);
    vec.push_back(node->val);
}


// === OTHER METHOdastruc ===

template <typename T>
void dastruc::RB_Tree<T>::rightRotate(RB_Node<T> *node)
{
    RB_Node<T> *newParent = node->left;

    if (node != root) {
        if (node == node->parent->left) node->parent->left = newParent;
        else node->parent->right = newParent;
        newParent->parent = node->parent;
    } else {
        root = newParent;
        newParent->parent = nullptr;
    }

    node->parent = newParent;
    node->left = newParent->right;
    newParent->right->parent = node;
    newParent->right = node;
}

template <typename T>
void dastruc::RB_Tree<T>::leftRotate(RB_Node<T> *node)
{
    RB_Node<T> *newParent = node->right;

    if (node != root) {
        if (node == node->parent->left) node->parent->left = newParent;
        else node->parent->right = newParent;
        newParent->parent = node->parent;
    } else {
        root = newParent;
        newParent->parent = nullptr;
    }

    node->parent = newParent;
    node->right = newParent->left;
    newParent->left->parent = node;
    newParent->left = node;
}


template <typename T>
dastruc::RB_Node<T>* dastruc::RB_Tree<T>::nodeSuccessor(RB_Node<T> *current)
{
    current = current->right;

    while (current->left != NIL) current = current->left;
    return current;
}


template <typename T>
void dastruc::RB_Tree<T>::deleteNode(RB_Node<T> *node)
{
    if (node == node->parent->left) node->parent->left = NIL;
    else node->parent->right = NIL;
    delete node;
}


// === PRINT METHOD FOR DEBUGGING ===

template <typename T>
void dastruc::RB_Tree<T>::printTree() { recursiveTreePrint(root, "ROOT", 0); }

template <typename T>
void dastruc::RB_Tree<T>::recursiveTreePrint(const RB_Node<T> *node, std::string prefix, std::size_t tabs)
{
    bool isNIL = node == NIL;

    for (int i = 0; i < tabs; i++) std::cout<<"  ";

    if (!isNIL) std::cout<<prefix<<" = "<<node->val<<(node->isRed ? " (red)" : " (black)")<<std::endl;
    else {
        std::cout<<prefix<<" = nil"<<std::endl;
        return;
    }

    recursiveTreePrint(node->left, std::to_string(node->val)+" -> L", tabs+1);
    recursiveTreePrint(node->right, std::to_string(node->val)+" -> R", tabs+1);
}