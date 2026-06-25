/*
 * Title: Binary Search Trees
 * Author: Bartu Güner
 * ID: 22302781
 * Section: 1
 * Assignment: 1
 * Description: Header file for BinaryNode class representing a single node in a BST.
 */

#ifndef BINARY_NODE_H
#define BINARY_NODE_H

class BinaryNode {
private:
    int item;
    BinaryNode* leftChildPtr;
    BinaryNode* rightChildPtr;

public:
    BinaryNode();
    BinaryNode(const int& nodeItem);
    BinaryNode(const int& nodeItem, BinaryNode* left, BinaryNode* right);

    void setItem(const int& nodeItem);
    int getItem() const;

    void setLeftChildPtr(BinaryNode* left);
    void setRightChildPtr(BinaryNode* right);

    BinaryNode* getLeftChildPtr() const;
    BinaryNode* getRightChildPtr() const;

    bool isLeaf() const;
};

#endif
