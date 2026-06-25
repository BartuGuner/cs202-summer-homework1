/*
 * Title: Binary Search Trees
 * Author: Bartu Güner
 * ID: 22302781
 * Section: 1
 * Assignment: 1
 * Description: Implementation of BinarySearchTree class with all required operations.
 */

#include "BinarySearchTree.h"
#include "Queue.h"
#include <iostream>
using namespace std;

// ============================================================
// Constructor / Destructor
// ============================================================

BinarySearchTree::BinarySearchTree() : root(nullptr) {}

BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

void BinarySearchTree::destroyTree(BinaryNode* node) {
    if (node == nullptr) return;
    destroyTree(node->getLeftChildPtr());
    destroyTree(node->getRightChildPtr());
    delete node;
}

// ============================================================
// Public interface
// ============================================================

bool BinarySearchTree::isEmpty() const {
    return root == nullptr;
}

int BinarySearchTree::getHeight() const {
    return heightHelper(root);
}

int BinarySearchTree::getNumberOfNodes() const {
    return countHelper(root);
}

bool BinarySearchTree::add(const int newEntry) {
    bool success = false;
    root = addHelper(root, newEntry, success);
    return success;
}

bool BinarySearchTree::remove(const int anEntry) {
    bool success = false;
    root = removeHelper(root, anEntry, success);
    return success;
}

bool BinarySearchTree::contains(const int anEntry) const {
    return containsHelper(root, anEntry);
}

void BinarySearchTree::preorderTraverse() const {
    preorderHelper(root);
}

void BinarySearchTree::inorderTraverse() const {
    inorderHelper(root);
}

void BinarySearchTree::postorderTraverse() const {
    postorderHelper(root);
}

/*
 * levelorderTraverse:
 *   Uses a custom Queue (no STL). The root is enqueued first.
 *   Each iteration dequeues the front node, prints it, then enqueues
 *   its left and right children (if they exist). This naturally
 *   processes nodes level by level, left to right.
 *   Time complexity: O(n) — every node is enqueued and dequeued exactly once.
 */
void BinarySearchTree::levelorderTraverse() const {
    if (root == nullptr) {
        return;
    }

    Queue q;
    q.enqueue(root);

    while (!q.isEmpty()) {
        BinaryNode* current = q.front();
        q.dequeue();

        cout << current->getItem() << "\n";

        if (current->getLeftChildPtr()  != nullptr)
            q.enqueue(current->getLeftChildPtr());
        if (current->getRightChildPtr() != nullptr)
            q.enqueue(current->getRightChildPtr());
    }
}

int BinarySearchTree::span(const int a, const int b) const {
    return spanHelper(root, a, b);
}

void BinarySearchTree::mirror() {
    mirrorHelper(root);
}

// ============================================================
// Private helpers
// ============================================================

int BinarySearchTree::heightHelper(BinaryNode* node) const {
    if (node == nullptr) return 0;
    int leftH  = heightHelper(node->getLeftChildPtr());
    int rightH = heightHelper(node->getRightChildPtr());
    return 1 + (leftH > rightH ? leftH : rightH);
}

int BinarySearchTree::countHelper(BinaryNode* node) const {
    if (node == nullptr) return 0;
    return 1 + countHelper(node->getLeftChildPtr())
             + countHelper(node->getRightChildPtr());
}

/*
 * addHelper:
 *   Recursively walks left or right depending on comparison.
 *   Duplicate values are rejected (success stays false).
 */
BinaryNode* BinarySearchTree::addHelper(BinaryNode* node, const int newEntry, bool& success) {
    if (node == nullptr) {
        success = true;
        return new BinaryNode(newEntry);
    }

    if (newEntry < node->getItem()) {
        node->setLeftChildPtr(addHelper(node->getLeftChildPtr(), newEntry, success));
    } else if (newEntry > node->getItem()) {
        node->setRightChildPtr(addHelper(node->getRightChildPtr(), newEntry, success));
    }
    // newEntry == node->getItem(): duplicate, success remains false

    return node;
}

/*
 * removeLeftmost:
 *   Finds the leftmost (minimum) node in the subtree rooted at 'node',
 *   stores its value in 'inorderSuccessor', removes it, and returns
 *   the updated subtree root.
 */
BinaryNode* BinarySearchTree::removeLeftmost(BinaryNode* node, int& inorderSuccessor) {
    if (node->getLeftChildPtr() == nullptr) {
        // This IS the leftmost node
        inorderSuccessor = node->getItem();
        BinaryNode* rightChild = node->getRightChildPtr();
        delete node;
        return rightChild;
    }
    node->setLeftChildPtr(removeLeftmost(node->getLeftChildPtr(), inorderSuccessor));
    return node;
}

/*
 * removeHelper:
 *   Standard BST removal:
 *   - Leaf → just delete.
 *   - One child → replace with that child.
 *   - Two children → replace value with inorder successor (leftmost of
 *     right subtree), then remove the inorder successor from the right subtree.
 */
BinaryNode* BinarySearchTree::removeHelper(BinaryNode* node, const int anEntry, bool& success) {
    if (node == nullptr) {
        success = false;
        return nullptr;
    }

    if (anEntry < node->getItem()) {
        node->setLeftChildPtr(removeHelper(node->getLeftChildPtr(), anEntry, success));
    } else if (anEntry > node->getItem()) {
        node->setRightChildPtr(removeHelper(node->getRightChildPtr(), anEntry, success));
    } else {
        // Found the node to remove
        success = true;

        if (node->getLeftChildPtr() == nullptr && node->getRightChildPtr() == nullptr) {
            // Case 1: leaf
            delete node;
            return nullptr;
        } else if (node->getLeftChildPtr() == nullptr) {
            // Case 2a: only right child
            BinaryNode* temp = node->getRightChildPtr();
            delete node;
            return temp;
        } else if (node->getRightChildPtr() == nullptr) {
            // Case 2b: only left child
            BinaryNode* temp = node->getLeftChildPtr();
            delete node;
            return temp;
        } else {
            // Case 3: two children — replace with inorder successor
            int successorValue;
            node->setRightChildPtr(
                removeLeftmost(node->getRightChildPtr(), successorValue));
            node->setItem(successorValue);
        }
    }
    return node;
}

bool BinarySearchTree::containsHelper(BinaryNode* node, const int anEntry) const {
    if (node == nullptr) return false;
    if (anEntry == node->getItem()) return true;
    if (anEntry < node->getItem())
        return containsHelper(node->getLeftChildPtr(), anEntry);
    return containsHelper(node->getRightChildPtr(), anEntry);
}

void BinarySearchTree::preorderHelper(BinaryNode* node) const {
    if (node == nullptr) return;
    cout << node->getItem() << "\n";
    preorderHelper(node->getLeftChildPtr());
    preorderHelper(node->getRightChildPtr());
}

void BinarySearchTree::inorderHelper(BinaryNode* node) const {
    if (node == nullptr) return;
    inorderHelper(node->getLeftChildPtr());
    cout << node->getItem() << "\n";
    inorderHelper(node->getRightChildPtr());
}

void BinarySearchTree::postorderHelper(BinaryNode* node) const {
    if (node == nullptr) return;
    postorderHelper(node->getLeftChildPtr());
    postorderHelper(node->getRightChildPtr());
    cout << node->getItem() << "\n";
}

/*
 * spanHelper:
 *   Efficient range count exploiting BST ordering:
 *   - If node->item < a  → the entire left subtree is also < a, skip it,
 *     recurse only right.
 *   - If node->item > b  → the entire right subtree is also > b, skip it,
 *     recurse only left.
 *   - Otherwise node->item is in [a,b]: count it and recurse both sides.
 *
 *   Time complexity: O(k + h), where k = number of nodes in range and
 *   h = height of the tree.  This is optimal — we never visit a node
 *   that cannot possibly contribute to the count.
 */
int BinarySearchTree::spanHelper(BinaryNode* node, const int a, const int b) const {
    if (node == nullptr) return 0;

    int val = node->getItem();

    if (val < a) {
        // Entire left subtree is also < a; only right can have values >= a
        return spanHelper(node->getRightChildPtr(), a, b);
    }

    if (val > b) {
        // Entire right subtree is also > b; only left can have values <= b
        return spanHelper(node->getLeftChildPtr(), a, b);
    }

    // val is in [a, b]: count this node + both subtrees
    return 1
         + spanHelper(node->getLeftChildPtr(),  a, b)
         + spanHelper(node->getRightChildPtr(), a, b);
}

/*
 * mirrorHelper:
 *   Recursively swaps left and right child pointers at every node.
 *   Applying mirror() twice restores the original BST.
 *   Time complexity: O(n) — visits every node exactly once.
 */
void BinarySearchTree::mirrorHelper(BinaryNode* node) {
    if (node == nullptr) return;

    // Recurse into children first (post-order swap)
    mirrorHelper(node->getLeftChildPtr());
    mirrorHelper(node->getRightChildPtr());

    // Swap left and right pointers
    BinaryNode* temp = node->getLeftChildPtr();
    node->setLeftChildPtr(node->getRightChildPtr());
    node->setRightChildPtr(temp);
}
