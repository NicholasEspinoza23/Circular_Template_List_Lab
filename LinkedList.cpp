//
// Nicholas Espinoza 3/21/26
//

#include "LinkedList.h"
#include "Media.h"

#ifndef CIRCULAR_LINKEDLIST_H
#define CIRCULAR_LINKEDLIST_H

#include <iostream>

// Template Node
template <typename T>
struct Node {
    T* data;
    Node* next;

    Node(T* media) : data(media), next(nullptr) {}
};

// Template LinkedList
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;

public:
    LinkedList() : head(nullptr), tail(nullptr), current(nullptr) {}
    ~LinkedList() {
        if (!head) return;
        Node<T>* node = head;
        do {
            Node<T>* nextNode = node->next;
            delete node->data;
            delete node;
            node = nextNode;
        } while (node != head);
        head = tail = current = nullptr;
    }

    void insert(T* item) {
        Node<T>* newNode = new Node<T>(item);
        if (!head) {
            head = tail = newNode;
            tail->next = head; // circular
        } else {
            tail->next = newNode;
            tail = newNode;
            tail->next = head; // circular
        }
    }

    void displayList() const {
        if (!head) {
            std::cout << "[Playlist empty]" << std::endl;
            return;
        }
        Node<T>* node = head;
        int index = 1;
        do {
            std::cout << index++ << ". " << node->data->toString() << std::endl;
            node = node->next;
        } while (node != head);
    }

    void playNext() {
        if (!head) return;
        if (!current) current = head;
        current->data->play();
        current = current->next;
    }
};

#endif