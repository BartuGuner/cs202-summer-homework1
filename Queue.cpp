/*
 * Title: Binary Search Trees
 * Author: Bartu Güner
 * ID: 22302781
 * Section: 1
 * Assignment: 1
 * Description: Implementation of a linked-list-based Queue of BinaryNode pointers.
 */

#include "Queue.h"

Queue::Queue() : frontPtr(nullptr), backPtr(nullptr), count(0) {}

Queue::~Queue() {
    while (!isEmpty()) {
        dequeue();
    }
}

bool Queue::isEmpty() const {
    return count == 0;
}

void Queue::enqueue(BinaryNode* item) {
    QueueNode* newNode = new QueueNode(item);
    if (isEmpty()) {
        frontPtr = newNode;
        backPtr  = newNode;
    } else {
        backPtr->next = newNode;
        backPtr       = newNode;
    }
    count++;
}

void Queue::dequeue() {
    if (isEmpty()) return;
    QueueNode* temp = frontPtr;
    frontPtr        = frontPtr->next;
    if (frontPtr == nullptr) backPtr = nullptr;
    delete temp;
    count--;
}

BinaryNode* Queue::front() const {
    if (isEmpty()) return nullptr;
    return frontPtr->data;
}

int Queue::size() const {
    return count;
}
