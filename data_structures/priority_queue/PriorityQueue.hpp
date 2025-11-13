#pragma once

#include <stdexcept>


namespace dastruc {

    template <typename T>
    struct PQ_Item {
        T val;
        int priority;
        unsigned short int timestamp;

        PQ_Item();
        PQ_Item(unsigned short int);
    };

/*
 *      Priority Queue implemented using MIN HEAP Data Structure
 *      Order of an element in the queue is determined by the 
 *      "priority" variable of the PQ_Item struct. If priorities
 *      are the same, the "timestamp" values will be compared.   
 */

    template <typename T>
    class PriorityQueue {
    public:
        PriorityQueue();
        PriorityQueue(int);
        ~PriorityQueue();       // Destructor due to dynamic allocation of memory

        T peek();
        void push(T, int);
        T pop();
        int size();
        bool contains(T);
        bool isEmpty();
        
    private:
        PQ_Item<T> *arr;
        int length;
        int cap;
        unsigned short int counter;

        // HELPER METHODS
        void checkCapacity();
        int getLChildIndex(int);
        int getRChildIndex(int);
        int getParentIndex(int);
        int getPriority(int);
        unsigned short int getOrder(int);

        bool hasLChild(int);
        bool hasRChild(int);
        bool hasParent(int);

        void swap(int, int);
        void heapifyUp();       // Method which swaps child with parent if priority of child is less
        void heapifyDown();     // Method which swaps parent with child if priority of parent is greater
    };
}

#include "PriorityQueue.tpp"