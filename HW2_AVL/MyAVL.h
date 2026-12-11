#pragma once
#include <iostream>
#include "NODE.h"

// Self-balancing AVL Binary Search Tree
//  - height of an empty tree = 0, a single-node tree = 1
//  - bf = height(left) - height(right)
//  - duplicate keys are ignored
//  - deleting a node with two children uses its in-order successor
class MyAVL {
private:
    NODE* root;

    // ---------- private helpers ----------
    int height(NODE* node) const;                 // height of a subtree
    void updateBF(NODE* node);                    // bf = height(left) - height(right)
    NODE* rotateLeft(NODE* subroot);              // used for RR (and RL)
    NODE* rotateRight(NODE* subroot);             // used for LL (and LR)
    NODE* rebalance(NODE* subroot);               // update bf + apply LL/RR/LR/RL
    NODE* insertNode(NODE* subroot, int data);    // recursive insertion
    NODE* deleteNode(NODE* subroot, int data);    // recursive deletion
    void inOrder(NODE* subroot) const;
    void kthSmallest(NODE* subroot, int k, int& counter, int& result) const;
    int countInRange(NODE* subroot, int low, int high) const;
    int checkBalanced(NODE* subroot, bool& balanced) const;
    NODE* copyTree(NODE* subroot) const;          // recursive deep copy
    void destroyTree(NODE* subroot);              // post-order delete

public:
    // ---------- constructors, copy control and destructor ----------
    MyAVL();
    MyAVL(int arr[], int size);
    MyAVL(const MyAVL& other);
    MyAVL& operator=(const MyAVL& other);
    ~MyAVL();

    // ---------- operations ----------
    void insertData(int data);
    void deleteData(int data);
    int getHeight() const;
    void printAncestors(int data) const;
    void printInOrder() const;
    int findKthSmallest(int k) const;
    int countNodesInRange(int low, int high) const;
    bool isBalanced() const;

    // ---------- friend functions ----------
    friend void printLevelOrder(const MyAVL& tree);
    friend std::istream& operator>>(std::istream& in, MyAVL& tree);
};

void printLevelOrder(const MyAVL& tree);
std::istream& operator>>(std::istream& in, MyAVL& tree);
