#pragma once

#include <stdexcept>


namespace dastruc {

    template <typename K, typename V>
    struct Node_HM {
        K key;
        V value;
        bool empty;

        Node_HM();
    };

/*
 *      The HashMap class is implemented using an array of default size 16
 *      and a load factor of 0.75. This class will utilize the
 *      open addressing scheme, and will use the Double Hashing method of
 *      probing.
 * 
 *      The constructor will take 2 optional arguments, 2 lambda expressions
 *      1st lambda is the hash function. If no argument given -> { return (int)key; }
 *          - HashMap will assume keys can be typecasted to int
 *      2nd lambda compares 2 keys. If no argument given -> { return keyA == keyB; }
 *          - HashMap will use == regardless of whether the key is a value or reference type
 */

    template <typename K, typename V>
    class HashMap {
    public:
        HashMap(int (*)(K) = [](K key)->int { return (int)key; },             // lambda to convert key to hash value
                bool (*)(K, K) = [](K k1, K k2)->bool { return k1 == k2; });  // lambda to compare 2 keys
        ~HashMap();

        void put(K, V);
        V get(K);

        void clear();
        int size();
        
    private:
        static const short unsigned int DEFAULT_CAPACITY;
        static const double LF;

        Node_HM<K, V> *arr;
        unsigned short int elements;
        unsigned short int length;
        int (*hash)(K);
        bool (*key_isEqual)(K, K);

        int index(K, int);          // method which does the double hashing using hash() func
        void resizeArr();

    };
}

#include "HashMap.tpp"