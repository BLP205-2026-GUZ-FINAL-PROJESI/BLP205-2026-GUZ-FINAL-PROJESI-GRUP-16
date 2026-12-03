#ifndef STACK_H
#define STACK_H

#include "Models.h"
#include <iostream>

class ActionStack {
private:
    struct Node {
        Action data;
        Node* next;

        explicit Node(const Action& action) : data(action), next(NULL) {}
    };

    Node* topNode;
    int count;

public:
    ActionStack() : topNode(NULL), count(0) {}

    ~ActionStack() {
        clear();
    }

    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;

    bool isEmpty() const {
        return topNode == NULL;
    }

    int size() const {
        return count;
    }

    // Add a new operation to the top of the stack.
    void push(const Action& action) {
        Node* newNode = new Node(action);
        newNode->next = topNode;
        topNode = newNode;
        ++count;
    }

    // Remove and return the top operation.
    bool pop(Action& removedAction) {
        if (isEmpty()) {
            return false;
        }

        Node* temp = topNode;
        removedAction = temp->data;
        topNode = topNode->next;
        delete temp;
        --count;
        return true;
    }

    // Read the top operation without removing it.
    bool peek(Action& topAction) const {
        if (isEmpty()) {
            return false;
        }

        topAction = topNode->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            std::cout << "Islem gecmisi bos.\n";
            return;
        }

        std::cout << "\nIslem gecmisi (LIFO - en yeni once):\n";
        const Node* current = topNode;
        int position = 1;

        while (current != NULL) {
            std::cout << position << ". " << current->data.description << "\n";
            current = current->next;
            ++position;
        }

        std::cout << "Toplam kayit sayisi: " << count << "\n";
    }

    void clear() {
        while (topNode != NULL) {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }

        count = 0;
    }
};

#endif
