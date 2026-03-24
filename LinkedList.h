#ifndef CIRCULAR_LINKEDLIST_H
#define CIRCULAR_LINKEDLIST_H

#include <iostream>
//
// Nicholas Espinoza 3/21/26
//
// =======================
// Template Node
// =======================
template <typename T>
struct Node {
    T* data;
    Node* next;

    Node(T* item) : data(item), next(nullptr) {}
};

// =======================
// Template LinkedList (Circular)
// =======================
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;

public:
    // Constructor
    LinkedList() : head(nullptr), tail(nullptr), current(nullptr) {}

    // Destructor (handles circular list)
    ~LinkedList() {
        if (!head) return;

        Node<T>* node = head;
        do {
            Node<T>* nextNode = node->next;
            delete node->data; // delete object (Song/Podcast)
            delete node;       // delete node
            node = nextNode;
        } while (node != head);

        head = tail = current = nullptr;

        std::cout << "\n[Playlist cleanup complete.]" << std::endl;
    }

    // Insert at end (maintains circular structure)
    void insert(T* item) {
        Node<T>* newNode = new Node<T>(item);

        if (!head) {
            head = tail = newNode;
            tail->next = head;
            current = head; // start playback here
        } else {
            tail->next = newNode;
            tail = newNode;
            tail->next = head;
        }
    }

    // Display playlist
    void displayList() const {
        if (!head) {
            std::cout << "[Playlist empty]" << std::endl;
            return;
        }

        std::cout << "\n--- Playlist ---" << std::endl;

        Node<T>* node = head;
        int index = 1;

        do {
            std::cout << index++ << ". "
                      << node->data->toString() << std::endl;
            node = node->next;
        } while (node != head);

        std::cout << "----------------" << std::endl;
    }

    // Play next (circular playback)
    void playNext() {
        if (!head) {
            std::cout << "[Playlist empty]" << std::endl;
            return;
        }

        if (!current) current = head;

        current->data->play();
        current = current->next;
    }
};

#endif