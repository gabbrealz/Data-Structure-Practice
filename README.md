<h1 align="center"><b>Data Structure Practice</b></h1>

<p align="center">A collection of data structures I wrote in C++ to learn and understand them.</p>

## About This Repository
I would not call this a project or program that has a specific purpose. This is simply a collection of data structures that I implemented in C++ for educational purposes. I have implemented the following data structures thus far:

- Linked List
- Hash Map
    - Collision resolution technique: Open Addressing
    - Probing technique: Double Hashing
- Priority Queue
- AVL Tree
    - Recursive implementation
- Red-Black Tree
    - Iterative implementation (Each node has a parent pointer)

## How It's Made
Each data structure was implemented by creating 1 header file (`.hpp`), and 1 template implementation file (`.tpp`). They are written in C++ code as template classes, since data structures, by design, should be able to handle different data types.

None of the implementation logic I have written for any of these data structures were copied from textbook implementations. They were done by studying the key principles and properties of each data structure then using that knowledge for the implementation.

## Lessons Learned
Throughout my experience implementing different data structures, I have learned countless things about **C++**, low-level concepts like **memory management**, and of course, **data structures**. These include:
- **C++ concepts**
    - Learned about how **template classes** work
    - Learned about how **namespaces** work (this is the first time I used C++ without `using namespace std;`)
    - Learned about how **headers** (`.hpp`) and **template implementation files** (`.tpp`) work
- **Low-level concepts**
    - Learned about the concept of **pointers** and **dynamic memory allocation**
    - Learned about the concept of **references** (aliases for existing variables)
- **Data structures**
    - *Hash Map*
        - Learned about **hash collision resolution techniques** like separate chaining and open addressing.
        - Learned about **probing techniques** for open addressing like linear probing, quadratic probing, and double hashing.
        - Learned about the trade-offs between choosing different collision resolution techniques and probing techniques. 
        - Learned about the concept of **hashing** in general.
    - *Priority Queue*
        - Learned about **heap operations**
    - *AVL Tree*
        - Learned about **self-balancing binary search trees**
        - Learned about **how AVL Trees operate**
    - *Red-Black Tree*
        - Learned about **how Red-Black Trees operate**
        - Learned about the trade-offs and differences between AVL Trees and Red-Black Trees.

## Installation
1. Install the GNU Compiler Collection (GCC)
2. Clone the repository and compile the code:
    ```bash
    git clone https://github.com/gabbrealz/Data-Structure-Practice.git
    cd Data-Structure-Practice
    g++ -o main main.cpp
3. Run the executable with this command: `./main`

The `main` executable itself does not do much. This repository simply documents the data structures I have implemented for educational purposes.