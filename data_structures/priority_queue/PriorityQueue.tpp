#pragma once
#include "PriorityQueue.hpp"


template <typename T> dastruc::PQ_Item<T>::PQ_Item() {}
template <typename T> dastruc::PQ_Item<T>::PQ_Item(unsigned short int pos) : timestamp(pos) {}


template <typename T>
dastruc::PriorityQueue<T>::PriorityQueue() : length(0), cap(3), counter(0), arr(new PQ_Item<T>[3]()) {}

template <typename T>
dastruc::PriorityQueue<T>::PriorityQueue(int capacity) : length(0), cap(capacity), counter(0), arr(new PQ_Item<T>[capacity]()) {}

template <typename T> dastruc::PriorityQueue<T>::~PriorityQueue() {delete[] arr;}


template <typename T> int dastruc::PriorityQueue<T>::getLChildIndex(int parentIndex) {return parentIndex*2 + 1;}
template <typename T> int dastruc::PriorityQueue<T>::getRChildIndex(int parentIndex) {return parentIndex*2 + 2;}
template <typename T> int dastruc::PriorityQueue<T>::getParentIndex(int childIndex) {return (childIndex - 1)/2;}
template <typename T> int dastruc::PriorityQueue<T>::getPriority(int index) {return arr[index].priority;}
template <typename T> unsigned short int dastruc::PriorityQueue<T>::getOrder(int index) {return arr[index].timestamp;}

template <typename T> bool dastruc::PriorityQueue<T>::hasLChild(int index) {return getLChildIndex(index) < length;}
template <typename T> bool dastruc::PriorityQueue<T>::hasRChild(int index) {return getRChildIndex(index) < length;}
template <typename T> bool dastruc::PriorityQueue<T>::hasParent(int index) {return index != 0;}


template <typename T>
void dastruc::PriorityQueue<T>::swap(int index1, int index2) {
    PQ_Item<T> item = arr[index1];
    arr[index1] = arr[index2];
    arr[index2] = item;
}

template <typename T>
void dastruc::PriorityQueue<T>::checkCapacity() {
    if (length >= cap) {
        cap *= 2;
        PQ_Item<T> *newArr = new PQ_Item<T>[cap]();

        for (int i=0; i<length; i++) newArr[i] = arr[i];

        delete arr;
        arr = newArr;
    }
}


template <typename T>
void dastruc::PriorityQueue<T>::heapifyUp() {
    int index = length - 1;
    int parentIndex = getParentIndex(index);

    while (hasParent(index) && getPriority(parentIndex) > getPriority(index)) {
        swap(index, parentIndex);
        index = parentIndex;
        parentIndex = getParentIndex(index);
    }
}

template <typename T>
void dastruc::PriorityQueue<T>::heapifyDown() {
    int index = 0;

    while (hasLChild(index)) {
        int childIndex = getLChildIndex(index);

        if (hasRChild(index)) {
            if ((getPriority(getRChildIndex(index)) < getPriority(childIndex)) || 
                getPriority(getRChildIndex(index)) == getPriority(childIndex) && getOrder(getRChildIndex(index)) < getOrder(childIndex))

                ++childIndex;
        }

        if ((getPriority(index) > getPriority(childIndex)) || 
            getPriority(index) == getPriority(childIndex) && getOrder(index) > getOrder(childIndex)) {

            swap(index, childIndex);
            index = childIndex;
            
        } else break;
    }
}


template <typename T>
T dastruc::PriorityQueue<T>::peek() { return arr[0].val; }


template <typename T>
void dastruc::PriorityQueue<T>::push(T value, int priority) {
    PQ_Item<T> newItem(counter++);
    newItem.val = value;
    newItem.priority = priority;

    checkCapacity();
    arr[length++] = newItem;

    heapifyUp();
}


template <typename T>
T dastruc::PriorityQueue<T>::pop() {
    if (length == 0) throw std::invalid_argument("NothingToPollInPriorityQueue");
    T polledValue = arr[0].val;

    arr[0] = arr[length-- - 1];
    heapifyDown();

    return polledValue;
}


template <typename T>
bool dastruc::PriorityQueue<T>::contains(T value) {
    for (int i=0; i<length; i++)
        if (arr[i].val == value) return true;
    return false;
}

template <typename T> bool dastruc::PriorityQueue<T>::isEmpty() {return length == 0;}
template <typename T> int dastruc::PriorityQueue<T>::size() {return length;}