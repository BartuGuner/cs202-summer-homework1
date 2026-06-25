/*
 * Title: Binary Search Trees
 * Author: Bartu Güner
 * ID: 22302781
 * Section: 1
 * Assignment: 1
 * Description: Implementation of BinaryNode class.
 */

#include "BinaryNode.h"

BinaryNode::BinaryNode()
    : item(0), leftChildPtr(nullptr), rightChildPtr(nullptr) {}

BinaryNode::BinaryNode(const int& nodeItem)
    : item(nodeItem), leftChildPtr(nullptr), rightChildPtr(nullptr) {}

BinaryNode::BinaryNode(const int& nodeItem, BinaryNode* left, BinaryNode* right)
    : item(nodeItem), leftChildPtr(left), rightChildPtr(right) {}

void BinaryNode::setItem(const int& nodeItem) {
    item = nodeItem;
}

int BinaryNode::getItem() const {
    return item;
}

void BinaryNode::setLeftChildPtr(BinaryNode* left) {
    leftChildPtr = left;
}

void BinaryNode::setRightChildPtr(BinaryNode* right) {
    rightChildPtr = right;
}

BinaryNode* BinaryNode::getLeftChildPtr() const {
    return leftChildPtr;
}

BinaryNode* BinaryNode::getRightChildPtr() const {
    return rightChildPtr;
}

bool BinaryNode::isLeaf() const {
    return (leftChildPtr == nullptr && rightChildPtr == nullptr);
}
