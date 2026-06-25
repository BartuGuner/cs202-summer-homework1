/*
 * Title: Binary Search Trees
 * Author: Bartu Güner
 * ID: 22302781
 * Section: 1
 * Assignment: 1
 * Description: Header file for BinarySearchTree class.
 */

#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include "BinaryNode.h"

class BinarySearchTree {
private:
    BinaryNode* root;

    // --- private helpers ---
    void destroyTree(BinaryNode* node);

    int heightHelper(BinaryNode* node) const;
    int countHelper(BinaryNode* node) const;

    BinaryNode* addHelper(BinaryNode* node, const int newEntry, bool& success);
    BinaryNode* removeHelper(BinaryNode* node, const int anEntry, bool& success);
    BinaryNode* removeLeftmost(BinaryNode* node, int& inorderSuccessor);

    bool containsHelper(BinaryNode* node, const int anEntry) const;

    void preorderHelper(BinaryNode* node)  const;
    void inorderHelper(BinaryNode* node)   const;
    void postorderHelper(BinaryNode* node) const;

    int  spanHelper(BinaryNode* node, const int a, const int b) const;
    void mirrorHelper(BinaryNode* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();

    bool isEmpty()          const;
    int  getHeight()        const;
    int  getNumberOfNodes() const;

    bool add(const int newEntry);
    bool remove(const int anEntry);
    bool contains(const int anEntry) const;

    void preorderTraverse()   const;
    void inorderTraverse()    const;
    void postorderTraverse()  const;
    void levelorderTraverse() const;

    int  span(const int a, const int b) const;
    void mirror();
};

#endif
