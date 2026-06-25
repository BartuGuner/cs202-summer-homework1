/*
 * Title: Binary Search Trees
 * Author: Bartu Güner
 * ID: 22302781
 * Section: 1
 * Assignment: 1
 * Description: Header for a simple linked-list-based Queue of BinaryNode pointers,
 *              used by levelorderTraverse. No STL is used.
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "BinaryNode.h"

struct QueueNode {
    BinaryNode* data;
    QueueNode* next;
    QueueNode(BinaryNode* d) : data(d), next(nullptr) {}
};

class Queue {
private:
    QueueNode* frontPtr;
    QueueNode* backPtr;
    int count;

public:
    Queue();
    ~Queue();

    bool isEmpty() const;
    void enqueue(BinaryNode* item);
    void dequeue();
    BinaryNode* front() const;
    int size() const;
};

#endif
