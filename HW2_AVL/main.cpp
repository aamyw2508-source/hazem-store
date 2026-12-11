#include <iostream>
#include <fstream>
#include "MyAVL.h"
using namespace std;

int main() {
    /* option 1: build from file
    MyAVL myTree; char fileName[64];
    cout << "Enter the file name: "; cin >> fileName;
    ifstream in(fileName); in >> myTree;
    */
    /* option 2: build from array */
    int data[] = { 19, 22, 16, 12, 11, 17, 30, 25, 35, 14 };
    MyAVL myTree(data, 10);
    myTree.printInOrder();          // 11 12 14 16 17 19 22 25 30 35
    printLevelOrder(myTree);        // See Figure 1
    myTree.insertData(27); myTree.insertData(40);
    cout << "Current Height = " << myTree.getHeight() << endl;
    myTree.insertData(18); myTree.insertData(28);
    cout << "Current Height = " << myTree.getHeight() << endl;
    myTree.deleteData(11); myTree.deleteData(16);
    myTree.deleteData(30); myTree.deleteData(40);
    cout << "Final Height = " << myTree.getHeight() << endl;
    myTree.printInOrder();
    printLevelOrder(myTree);        // See Figure 2
    myTree.printAncestors(27);
    cout << "4th Smallest = " << myTree.findKthSmallest(4) << endl;
    cout << "Count[15,28] = " << myTree.countNodesInRange(15, 28) << endl;
    cout << "Balanced = " << (myTree.isBalanced() ? "Yes" : "No") << endl;
    MyAVL copyTree = myTree;        // Verify deep copy independence
    copyTree.deleteData(25);
    myTree.printInOrder();          // Original tree must remain unchanged
    return 0;
}
