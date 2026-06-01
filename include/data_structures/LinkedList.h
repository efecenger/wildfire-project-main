#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <stdexcept>

template <typename T>
class LinkedList{

private:
    
    struct Node{
        T data;
        Node* next;

        explicit Node(T value) {
            data = value;
            next = nullptr;
        
        }
    
    };

    Node* head;
    int itemCount;

public:
    
    LinkedList();
    ~LinkedList();

    void push_back(T value);
    
    T& get(int index);
    
    const T& get(int index) const;
    
    bool isEmpty() const;
    
    int size() const;
    
    void print() const;
};

#include "../../src/data_structures/LinkedList.cpp"

#endif
    