#pragma once

#include <iostream>
#include <functional>
#include <optional>


namespace dastruc {

    template <typename T>
    struct RB_Node {
        T val;
        RB_Node<T> *left, *right, *parent;
        bool isRed;

        RB_Node(bool, RB_Node<T>*, RB_Node<T>*, RB_Node<T>*);
    };

    template <typename T>
    class RB_Tree {
    public:
        RB_Tree();
        RB_Tree(std::function<int(const T&, const T&)>);
        ~RB_Tree();

        bool insert(T);
        std::optional<T> get(const T);
        std::optional<T> remove(const T);

        std::vector<T> preOrder();
        std::vector<T> inOrder();
        std::vector<T> postOrder();

        void printTree();

        unsigned int size();

    private:
        static RB_Node<T> *NIL;

        RB_Node<T> *root;
        unsigned int elements;
        std::function<int(const T&, const T&)> compare;

        void fixInsert(RB_Node<T>*);
        void fixRemove(RB_Node<T>*);
        void fixDoubleBlack(RB_Node<T>*);

        void preOrderTraverse(RB_Node<T>*, std::vector<T>&);
        void inOrderTraverse(RB_Node<T>*, std::vector<T>&);
        void postOrderTraverse(RB_Node<T>*, std::vector<T>&);

        RB_Node<T>* nodeSuccessor(RB_Node<T>*);
        void leftRotate(RB_Node<T>*);
        void rightRotate(RB_Node<T>*);

        void deleteNode(RB_Node<T>*);

        void recursiveTreePrint(const RB_Node<T>*, std::string, std::size_t);
        void recursiveTreeDestructor(RB_Node<T>*);
    };
}

#include "RBTree.tpp"