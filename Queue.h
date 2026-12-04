#ifndef QUEUE_H
#define QUEUE_H

#include "Models.h"
#include <iostream>

class StudentQueue {
private:
    struct Node {
        Student data;
        Node* next;

        explicit Node(const Student& student) : data(student), next(NULL) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    StudentQueue() : frontNode(NULL), rearNode(NULL), count(0) {}

    ~StudentQueue() {
        clear();
    }

    StudentQueue(const StudentQueue&) = delete;
    StudentQueue& operator=(const StudentQueue&) = delete;

    bool isEmpty() const {
        return frontNode == NULL;
    }

    int size() const {
        return count;
    }

    // Add a student to the rear of the queue.
    void enqueue(const Student& student) {
        Node* newNode = new Node(student);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        ++count;
    }

    // Remove the student at the front of the queue.
    bool dequeue(Student& removedStudent) {
        if (isEmpty()) {
            return false;
        }

        Node* temp = frontNode;
        removedStudent = temp->data;
        frontNode = frontNode->next;

        if (frontNode == NULL) {
            rearNode = NULL;
        }

        delete temp;
        --count;
        return true;
    }

    // Restore a previously served student to the front.
    void addFront(const Student& student) {
        Node* newNode = new Node(student);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode = newNode;
        }

        ++count;
    }

    // Remove the most recently added student (used by Undo).
    bool removeRear(Student& removedStudent) {
        if (isEmpty()) {
            return false;
        }

        if (frontNode == rearNode) {
            removedStudent = frontNode->data;
            delete frontNode;
            frontNode = rearNode = NULL;
            --count;
            return true;
        }

        Node* current = frontNode;
        while (current->next != rearNode) {
            current = current->next;
        }

        removedStudent = rearNode->data;
        delete rearNode;
        rearNode = current;
        rearNode->next = NULL;
        --count;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            std::cout << "Kuyruk bos.\n";
            return;
        }

        std::cout << "\nBekleme listesi (FIFO - bastan sona):\n";
        const Node* current = frontNode;
        int position = 1;

        while (current != NULL) {
            std::cout << position << ". Ogrenci No: " << current->data.studentNo
                      << " | Ad soyad: " << current->data.fullName
                      << " | Kitap: " << current->data.requestedBook << "\n";
            current = current->next;
            ++position;
        }

        std::cout << "Toplam ogrenci sayisi: " << count << "\n";
    }

    void clear() {
        while (frontNode != NULL) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }

        rearNode = NULL;
        count = 0;
    }
};

#endif
