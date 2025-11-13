#pragma once

#include <stdexcept>

namespace dastruc {

    template <typename T>
    struct Node_LL {
        T val;
        Node_LL *next;
    };

    template <typename T>
    class LinkedList {
    public:
        LinkedList();
        T& operator[](unsigned int);

        void push_front(T);
        void push_back(T);
        void push_at(T, unsigned int);
        void pop_front();
        void pop_back();
        void pop_at(int);

        T get(unsigned int);
        void set(unsigned int, T);
        unsigned int indexOf(T);
        unsigned int size();
        bool isEmpty();

    private:
        Node_LL<T> *head;
        unsigned int elements;
    };
}

#include "LinkedList.tpp"