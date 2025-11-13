#pragma once
#include "LinkedList.hpp"


template <typename T>
dastruc::LinkedList<T>::LinkedList() : head(nullptr), elements(0) {}


template <typename T>
T& dastruc::LinkedList<T>::operator[](unsigned int index) {
    unsigned int counter = 0;
    Node_LL<T> *node = head;

    while (counter != index && node->next) {
        node = node->next;
        counter++;
    }
    if (counter != index)
        throw std::invalid_argument("LinkedListIndexOutOfBoundastruc");

    return node->val;
}

template <typename T>
void dastruc::LinkedList<T>::push_front(T value) {
    Node_LL<T> *myNode = new Node_LL<T>();

    myNode->val = value;
    myNode->next = head;

    head = myNode;
}

template <typename T>
void dastruc::LinkedList<T>::push_back(T value) {
    
    Node_LL<T> *myNode = new Node_LL<T>();
    myNode->val = value;

    if (!head) {
        head = myNode;
        return;
    }

    Node_LL<T> *node = head;
    while (node->next)
        node = node->next;

    node->next = myNode;
}

template <typename T>
void dastruc::LinkedList<T>::push_at(T value, unsigned int pos) {
    
    if (pos == 0) {
        insertAtBeginning(value);
        return;
    }

    Node_LL<T> *node = head;

    for (int i = 0; i < pos-1 && node; i++)
        node = node->next;
    if (!node)
        throw std::invalid_argument("LinkedListIndexOutOfBoundastruc");

    Node_LL<T> *myNode = new Node_LL<T>();
    myNode->val = value;
    myNode->next = node->next;
    node->next = myNode;
}

template <typename T>
void dastruc::LinkedList<T>::pop_front() {
    if (head) {
        Node_LL<T> *node = head;
        this->head = head->next;
        delete node;
    }
}

template <typename T>
void dastruc::LinkedList<T>::pop_back() {

    if (!head) return;
    if (!head->next) {  // if index 1 does not exist
        delete head;
        head = NULL;
        return;
    }

    Node_LL<T> *node = head;
    while (node->next->next) 
        node = node->next;

    delete node->next;
    node->next = NULL;
}

template <typename T>
void dastruc::LinkedList<T>::pop_at(int pos) {
    if (pos == 0) {
        pop_front();
        return;
    }

    Node_LL<T> *node = head;
    for (int i=0; i<pos-1 && node; i++)
        node = node->next;
    if (!node || !node->next)
        throw std::invalid_argument("LinkedListIndexOutOfBoundastruc");
    
    Node_LL<T> *nodeToDel = node->next;
    node->next = node->next->next;
    delete nodeToDel;
}

template <typename T>
unsigned int dastruc::LinkedList<T>::indexOf(T value) {
    unsigned int index = 0;
    Node_LL<T> *node = head;

    while (node->val != value && node->next) {
        node = node->next;
        index++;
    }
    if (node->val != value)
        throw std::invalid_argument("ElementNotInLinkedList"); 

    return index;
}

template <typename T>
void dastruc::LinkedList<T>::set(unsigned int index, T value) {
    unsigned int counter = 0;
    Node_LL<T> *node = head;

    while (counter != index && node->next) {
        node = node->next;
        counter++;
    }
    if (counter != index)
        throw std::invalid_argument("LinkedListIndexOutOfBoundastruc");

    node->val = value;
}

template <typename T>
T dastruc::LinkedList<T>::get(unsigned int index) {
    unsigned int counter = 0;
    Node_LL<T> *node = head;

    while (counter != index && node->next) {
        node = node->next;
        counter++;
    }
    if (counter != index)
        throw std::invalid_argument("LinkedListIndexOutOfBoundastruc");

    return node->val;
}

template <typename T>
unsigned int dastruc::LinkedList<T>::size() { return elements; }

template <typename T>
bool dastruc::LinkedList<T>::isEmpty() {
    return !head;
}