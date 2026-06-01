#ifndef QUEUE_H
#define QUEUE_H

template <typename T>
class Queue{

private:
    
    struct Node {
        T data;
        Node* next;

        explicit Node(T value) {
            data = value;
            next = nullptr;
        
        }
    
    };

    Node* frontNode;
    Node* rearNode;
    int itemCount;

    public:
    
    Queue();
    ~Queue();

    void enqueue(T value);
    
    T dequeue();
    
    bool isEmpty() const;
    
    int size() const;

};

#include "../../src/data_structures/Queue.cpp"

#endif
