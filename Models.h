#ifndef MODELS_H
#define MODELS_H

#include <string>

struct Student {
    std::string studentNo;
    std::string fullName;
    std::string requestedBook;
};

enum ActionType {
    ENQUEUE_ACTION,
    DEQUEUE_ACTION
};

struct Action {
    ActionType type;
    Student student;
    std::string description;
};

#endif
