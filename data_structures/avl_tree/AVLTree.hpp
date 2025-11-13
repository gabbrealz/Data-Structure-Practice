#pragma once

#include <iostream>
#include <cstdint>
#include <functional>
#include <optional>


namespace dastruc {

    template <typename T>
    struct AVL_Node {
        T val;
        AVL_Node *left, *right;
        std::uint8_t height;

        AVL_Node(T);
        ~AVL_Node();
    };

    template <typename T>
    class AVL_Tree {
    public:
        AVL_Tree();
        AVL_Tree(std::function<int(const T&, const T&)>);
        ~AVL_Tree();

        bool insert(const T);
        std::optional<T> get(const T);
        std::optional<T> remove(const T);

        std::vector<T> preOrder();
        std::vector<T> inOrder();
        std::vector<T> postOrder();

        void printTree();

        unsigned int size();

    private:
        AVL_Node<T> *root;
        unsigned int elements;
        std::function<int(const T&, const T&)> compare;

        bool recursiveInsert(AVL_Node<T>*&, const T&);
        std::optional<T> recursiveGet(AVL_Node<T>* const&, const T&);
        std::optional<T> recursiveRemove(AVL_Node<T>*&, const T&);

        void rightRotate(AVL_Node<T>*&);
        void leftRotate(AVL_Node<T>*&);

        int balanceFactor(const AVL_Node<T>* const&);
        std::uint8_t height(const AVL_Node<T>* const&);
        void updateHeight(AVL_Node<T>* const&);

        AVL_Node<T>*& nodeSuccessor(AVL_Node<T>*);

        void preOrderTraverse(const AVL_Node<T>*, std::vector<T>&);
        void inOrderTraverse(const AVL_Node<T>*, std::vector<T>&);
        void postOrderTraverse(const AVL_Node<T>*, std::vector<T>&);

        void recursiveTreePrint(const AVL_Node<T>*, std::string);
    };
}

#include "AVLTree.tpp"