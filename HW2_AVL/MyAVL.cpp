#include <iostream>
#include <string>
#include <queue>
#include "MyAVL.h"
using namespace std;

// =====================================================================
//                      Constructors & Rule of Three
// =====================================================================

MyAVL::MyAVL() {
    root = nullptr;
}

MyAVL::MyAVL(int arr[], int size) {
    root = nullptr;
    for (int i = 0; i < size; i++)
        insertData(arr[i]);
}

// Deep copy constructor
MyAVL::MyAVL(const MyAVL& other) {
    root = copyTree(other.root);
}

// Copy assignment operator
MyAVL& MyAVL::operator=(const MyAVL& other) {
    if (this != &other) {          // self-assignment check
        destroyTree(root);         // free the old nodes
        root = copyTree(other.root);
    }
    return *this;
}

// Destructor
MyAVL::~MyAVL() {
    destroyTree(root);
    root = nullptr;
}

NODE* MyAVL::copyTree(NODE* subroot) const {
    if (subroot == nullptr)
        return nullptr;
    NODE* n = new NODE(subroot->data);
    n->bf = subroot->bf;
    n->left = copyTree(subroot->left);
    n->right = copyTree(subroot->right);
    return n;
}

void MyAVL::destroyTree(NODE* subroot) {
    if (subroot == nullptr)
        return;
    destroyTree(subroot->left);    // post-order: children first
    destroyTree(subroot->right);
    delete subroot;
}

// =====================================================================
//                     Height, Balance Factor, Rotations
// =====================================================================

int MyAVL::height(NODE* node) const {
    if (node == nullptr)
        return 0;
    int HL = height(node->left);
    int HR = height(node->right);
    return (HL > HR) ? (HL + 1) : (HR + 1);
}

void MyAVL::updateBF(NODE* node) {
    if (node != nullptr)
        node->bf = height(node->left) - height(node->right);
}

// Left rotation: the right child becomes the new subroot
NODE* MyAVL::rotateLeft(NODE* subroot) {
    NODE* P = subroot->right;      // pointer to the right child
    NODE* T2 = P->left;            // the left subtree of the right child
    P->left = subroot;
    subroot->right = T2;
    updateBF(subroot);             // the old subroot is now lower: update it first
    updateBF(P);
    return P;                      // new subroot
}

// Right rotation: the left child becomes the new subroot
NODE* MyAVL::rotateRight(NODE* subroot) {
    NODE* P = subroot->left;       // pointer to the left child
    NODE* T2 = P->right;           // the right subtree of the left child
    P->right = subroot;
    subroot->left = T2;
    updateBF(subroot);
    updateBF(P);
    return P;                      // new subroot
}

// Updates the bf of subroot and rebalances it if bf becomes +2 or -2
NODE* MyAVL::rebalance(NODE* subroot) {
    if (subroot == nullptr)
        return nullptr;

    updateBF(subroot);

    if (subroot->bf > 1) {                         // left heavy
        if (subroot->left->bf < 0)                 // LR case
            subroot->left = rotateLeft(subroot->left);
        return rotateRight(subroot);               // LL case (or 2nd step of LR)
    }
    if (subroot->bf < -1) {                        // right heavy
        if (subroot->right->bf > 0)                // RL case
            subroot->right = rotateRight(subroot->right);
        return rotateLeft(subroot);                // RR case (or 2nd step of RL)
    }
    return subroot;                                // already balanced
}

// =====================================================================
//                            Insertion
// =====================================================================

NODE* MyAVL::insertNode(NODE* subroot, int data) {
    if (subroot == nullptr)
        return new NODE(data);

    if (data < subroot->data)
        subroot->left = insertNode(subroot->left, data);
    else if (data > subroot->data)
        subroot->right = insertNode(subroot->right, data);
    else
        return subroot;                            // duplicate key: ignored

    return rebalance(subroot);
}

void MyAVL::insertData(int data) {
    root = insertNode(root, data);
}

// =====================================================================
//                             Deletion
// =====================================================================

NODE* MyAVL::deleteNode(NODE* subroot, int data) {
    if (subroot == nullptr)
        return nullptr;                            // key not found

    if (data < subroot->data)
        subroot->left = deleteNode(subroot->left, data);
    else if (data > subroot->data)
        subroot->right = deleteNode(subroot->right, data);
    else {
        // [1] leaf node  or  [2] one of its subtrees is empty
        if (subroot->left == nullptr || subroot->right == nullptr) {
            NODE* child = (subroot->left != nullptr) ? subroot->left : subroot->right;
            delete subroot;
            return child;                          // nullptr for a leaf
        }
        // [3] two children: replace with the in-order successor
        //     (the smallest node in the right subtree)
        NODE* successor = subroot->right;
        while (successor->left != nullptr)
            successor = successor->left;
        subroot->data = successor->data;           // copy data
        subroot->right = deleteNode(subroot->right, successor->data);
    }

    return rebalance(subroot);
}

void MyAVL::deleteData(int data) {
    NODE* p = root;                                // check that the key exists
    while (p != nullptr && p->data != data)
        p = (data < p->data) ? p->left : p->right;

    if (p == nullptr) {
        cout << "Node " << data << " does not exist in the tree." << endl;
        return;
    }
    root = deleteNode(root, data);
}

// =====================================================================
//                              Queries
// =====================================================================

int MyAVL::getHeight() const {
    return height(root);
}

void MyAVL::printAncestors(int data) const {
    queue<int> path;                               // ancestors from root to parent
    NODE* p = root;
    while (p != nullptr && p->data != data) {
        path.push(p->data);
        p = (data < p->data) ? p->left : p->right;
    }

    if (p == nullptr) {
        cout << "Node " << data << " does not exist in the tree." << endl;
        return;
    }
    if (path.empty()) {
        cout << "Node " << data << " is the root, it has no ancestors." << endl;
        return;
    }
    cout << "Ancestors of " << data << ": ";
    while (!path.empty()) {
        cout << path.front() << " ";
        path.pop();
    }
    cout << endl;
}

void MyAVL::inOrder(NODE* subroot) const {
    if (subroot == nullptr)
        return;
    inOrder(subroot->left);                        // process the left subtree
    cout << subroot->data << " ";                  // process the node
    inOrder(subroot->right);                       // process the right subtree
}

void MyAVL::printInOrder() const {
    if (root == nullptr) {
        cout << "Empty tree" << endl;
        return;
    }
    inOrder(root);
    cout << endl;
}

void MyAVL::kthSmallest(NODE* subroot, int k, int& counter, int& result) const {
    if (subroot == nullptr || counter >= k)        // stop once the k-th is found
        return;
    kthSmallest(subroot->left, k, counter, result);
    counter++;
    if (counter == k) {
        result = subroot->data;
        return;
    }
    kthSmallest(subroot->right, k, counter, result);
}

int MyAVL::findKthSmallest(int k) const {
    if (k < 1)
        return -1;
    int counter = 0;
    int result = -1;                               // stays -1 if k > number of nodes
    kthSmallest(root, k, counter, result);
    return result;
}

int MyAVL::countInRange(NODE* subroot, int low, int high) const {
    if (subroot == nullptr)
        return 0;
    if (subroot->data < low)                       // whole left subtree is < low
        return countInRange(subroot->right, low, high);
    if (subroot->data > high)                      // whole right subtree is > high
        return countInRange(subroot->left, low, high);
    return 1 + countInRange(subroot->left, low, high)
             + countInRange(subroot->right, low, high);
}

int MyAVL::countNodesInRange(int low, int high) const {
    return countInRange(root, low, high);
}

// Returns the height of subroot, and sets balanced = false if any stored bf is wrong
int MyAVL::checkBalanced(NODE* subroot, bool& balanced) const {
    if (subroot == nullptr)
        return 0;
    int HL = checkBalanced(subroot->left, balanced);
    int HR = checkBalanced(subroot->right, balanced);
    int realBF = HL - HR;
    if (subroot->bf != realBF || realBF < -1 || realBF > 1)
        balanced = false;
    return (HL > HR) ? (HL + 1) : (HR + 1);
}

bool MyAVL::isBalanced() const {
    bool balanced = true;
    checkBalanced(root, balanced);
    return balanced;
}

// =====================================================================
//                          Friend functions
// =====================================================================

// Breadth-first traversal using a queue, each level on a separate line
void printLevelOrder(const MyAVL& tree) {
    if (tree.root == nullptr) {
        cout << "Empty tree" << endl;
        return;
    }
    queue<NODE*> q;
    q.push(tree.root);
    int level = 0;
    while (!q.empty()) {
        int levelSize = (int)q.size();             // number of nodes in this level
        cout << "Level " << level << ": ";
        for (int i = 0; i < levelSize; i++) {
            NODE* p = q.front();
            q.pop();
            cout << p->data << "(bf=";
            if (p->bf > 0)
                cout << "+";
            cout << p->bf << ")  ";
            if (p->left != nullptr)
                q.push(p->left);
            if (p->right != nullptr)
                q.push(p->right);
        }
        cout << endl;
        level++;
    }
}

// Reads the node count, then the values, and builds the AVL tree.
// Any text that is not a number (e.g. "#of nodes") is skipped.
istream& operator>>(istream& in, MyAVL& tree) {
    tree.destroyTree(tree.root);                   // build a new tree
    tree.root = nullptr;

    int n;
    if (!(in >> n))
        return in;

    int count = 0, value;
    while (count < n) {
        if (in >> value) {
            tree.insertData(value);
            count++;
        }
        else {
            if (in.eof())
                break;
            in.clear();                            // skip a non-numeric word
            string word;
            in >> word;
        }
    }
    return in;
}
