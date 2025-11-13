#pragma once
#include "HashMap.hpp"


template <typename K, typename V> dastruc::Node_HM<K, V>::Node_HM() : empty(true) {}


template <typename K, typename V> const short unsigned int dastruc::HashMap<K, V>::DEFAULT_CAPACITY = 17;
template <typename K, typename V> const double dastruc::HashMap<K, V>::LF = 0.75;


template <typename K, typename V>
dastruc::HashMap<K, V>::HashMap(int (*hashptr)(K), bool (*equalsptr)(K, K))
    : arr(new dastruc::Node_HM<K, V>[DEFAULT_CAPACITY]())
    , length(DEFAULT_CAPACITY)
    , elements(0)
    , hash(hashptr)
    , key_isEqual(equalsptr) {}
                            

template <typename K, typename V>
dastruc::HashMap<K, V>::~HashMap() { delete[] arr; }       // DESTRUCTOR IMPLEMENTATION


template <typename K, typename V>
void dastruc::HashMap<K, V>::resizeArr() {

    Node_HM<K, V> *newArr = new Node_HM<K, V>[length*2]();
    Node_HM<K, V> myNode;
    int counter = 1;

    for (int i=0; i < length; i++) {
        if (arr[i].empty) continue;

        counter = 1;
        while (!newArr[index(arr[i].key, counter++)].empty);

        myNode.key = arr[i].key;
        myNode.value = arr[i].value;
        myNode.empty = false;
        newArr[index(arr[i].key, counter-1)] = myNode;
    }

    length *= 2;

    delete[] arr;
    arr = newArr;
}


template <typename K, typename V>
int dastruc::HashMap<K, V>::index(K key, int offset) {
    int h = hash(key);
    return ( (h % length) + offset*(11 - (h%11)) ) % length;
}


template <typename K, typename V>
void dastruc::HashMap<K, V>::put(K key, V value) {
    int counter = 1;

    Node_HM<K, V> myNode;
    while (!(myNode = arr[index(key, counter++)]).empty)
        if (key_isEqual(myNode.key, key)) break;

    if (myNode.empty) {
        elements++;
        myNode.empty = false;
        myNode.key = key;
    }
    myNode.value = value;
    arr[index(key, counter-1)] = myNode;

    if (elements/length > LF) resizeArr();
}


template <typename K, typename V>
V dastruc::HashMap<K, V>::get(K key) {
    int counter = 1;
    
    while (!arr[index(key, counter)].empty) {
        if (key_isEqual(arr[index(key, counter)].key, key))
            return arr[index(key, counter)].value;
        counter++;
    }
        
    throw std::invalid_argument("KeyOutOfRange");
}


template <typename K, typename V>
void dastruc::HashMap<K, V>::clear() {
    delete[] arr;
    arr = new Node_HM<K, V>[DEFAULT_CAPACITY]();
    length = DEFAULT_CAPACITY;
    elements = 0;
}


template <typename K, typename V>
int dastruc::HashMap<K, V>::size() {return elements;}