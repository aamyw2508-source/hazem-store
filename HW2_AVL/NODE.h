#pragma once

// A node in an AVL binary search tree.
// bf (balance factor) = height(left) - height(right)
class NODE {
public:
    int data;      // integer key stored in the node
    int bf;        // balance factor
    NODE* left;    // pointer to the left child
    NODE* right;   // pointer to the right child

    NODE();               // default constructor
    NODE(int value);      // parameterized constructor
};
