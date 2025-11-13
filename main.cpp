#include "data_structures/avl_tree/AVLTree.hpp"
#include "data_structures/hash_map/HashMap.hpp"
#include "data_structures/linked_list/LinkedList.hpp"
#include "data_structures/priority_queue/PriorityQueue.hpp"
#include "data_structures/red_black_tree/RBTree.hpp"


int main()
{
    dastruc::RB_Tree<int> tree;

    int data[9] = { 1,2,3,4,5,6,7,8,9 };

    for (int val : data) {
        if (!tree.insert(val)) std::cout <<"Failed to insert "<<val<<std::endl;
    }

    tree.remove(5);

    tree.printTree();

    return 0;
}