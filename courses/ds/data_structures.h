// ============================================================
//  data_structures.h
//  The three data structures used in this project:
//    1) StudentList  -> Singly Linked List  (the students)
//    2) WaitQueue    -> Linked Queue        (waitlist of a course)
//    3) ActionStack  -> Linked Stack        (history for "undo")
// ============================================================
#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// ============================================================
//  1) SINGLY LINKED LIST  ->  stores the students
// ============================================================
struct Student {
    int id;          // student id (unique)
    string name;     // student name
    Student* next;   // address of the next node, nullptr = end of list
};

class StudentList {
private:
    Student* head;   // the first node (nullptr = empty list)
    int count;       // how many students are inside

public:
    StudentList();
    ~StudentList();

    bool addStudent(int id, const string& name);
    Student* findStudent(int id) const;
    bool removeStudent(int id);
    void printAll() const;
    int size() const;
};

inline StudentList::StudentList() : head(nullptr), count(0) {}

// Frees every node so the program does not leak memory.
inline StudentList::~StudentList() {
    Student* current = head;
    while (current != nullptr) {
        Student* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

// Adds one node at the END of the list. Returns false if the id already exists.
inline bool StudentList::addStudent(int id, const string& name) {
    if (findStudent(id) != nullptr) {
        return false;                        // id must be unique
    }
    Student* node = new Student;             // create the node on the heap
    node->id = id;
    node->name = name;
    node->next = nullptr;

    if (head == nullptr) {
        head = node;                         // first student in the list
    } else {
        Student* current = head;
        while (current->next != nullptr) {   // walk to the last node
            current = current->next;
        }
        current->next = node;                // attach the new node after it
    }
    count++;
    return true;
}

// Looks for a student by id. Returns nullptr when there is no such student.
inline Student* StudentList::findStudent(int id) const {
    Student* current = head;
    while (current != nullptr) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// Removes one node from the list. Returns false if the id was not found.
inline bool StudentList::removeStudent(int id) {
    Student* previous = nullptr;
    Student* current = head;
    while (current != nullptr) {
        if (current->id == id) {
            if (previous == nullptr) {
                head = current->next;        // we are deleting the first node
            } else {
                previous->next = current->next;   // jump over the deleted node
            }
            delete current;                  // give the memory back
            count--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

// Prints the whole list from head to tail.
inline void StudentList::printAll() const {
    if (head == nullptr) {
        cout << "  (no students yet)\n";
        return;
    }
    cout << "  " << left << setw(8) << "ID" << setw(24) << "Name" << "\n";
    cout << "  " << string(32, '-') << "\n";
    Student* current = head;
    while (current != nullptr) {
        cout << "  " << left << setw(8) << current->id
             << setw(24) << current->name << "\n";
        current = current->next;
    }
}

inline int StudentList::size() const {
    return count;
}

// ============================================================
//  2) LINKED QUEUE  ->  waitlist of a course (FIFO)
// ============================================================
struct WaitNode {
    int studentId;
    WaitNode* next;
};

class WaitQueue {
private:
    WaitNode* front;   // the first in line (the one who leaves first)
    WaitNode* rear;    // the last in line (new ones are added here)
    int count;

public:
    WaitQueue();
    ~WaitQueue();
    WaitQueue(const WaitQueue&) = delete;             // a queue must not be copied
    WaitQueue& operator=(const WaitQueue&) = delete;

    void enqueue(int studentId);
    int dequeue();                          // returns -1 when the queue is empty
    bool removeById(int studentId);         // used by "undo"
    bool contains(int studentId) const;
    bool isEmpty() const;
    int size() const;
    void printIds() const;
};

inline WaitQueue::WaitQueue() : front(nullptr), rear(nullptr), count(0) {}

inline WaitQueue::~WaitQueue() {
    while (!isEmpty()) {
        dequeue();
    }
}

// Adds one student at the END of the queue.
inline void WaitQueue::enqueue(int studentId) {
    WaitNode* node = new WaitNode;
    node->studentId = studentId;
    node->next = nullptr;

    if (rear == nullptr) {          // the queue was empty
        front = node;
        rear = node;
    } else {
        rear->next = node;          // old last node points to the new one
        rear = node;                // the new node is now the last
    }
    count++;
}

// Takes the student at the FRONT out of the queue.
inline int WaitQueue::dequeue() {
    if (front == nullptr) {
        return -1;
    }
    WaitNode* temp = front;
    int id = temp->studentId;
    front = front->next;
    if (front == nullptr) {         // the queue became empty
        rear = nullptr;
    }
    delete temp;
    count--;
    return id;
}

// Removes a student from the middle of the queue (needed for undo).
// It pops every node and puts back the ones we want to keep.
inline bool WaitQueue::removeById(int studentId) {
    if (!contains(studentId)) {
        return false;
    }
    int total = count;
    for (int i = 0; i < total; i++) {
        int id = dequeue();
        if (id != studentId) {
            enqueue(id);            // keep the others in the same order
        }
    }
    return true;
}

inline bool WaitQueue::contains(int studentId) const {
    WaitNode* current = front;
    while (current != nullptr) {
        if (current->studentId == studentId) {
            return true;
        }
        current = current->next;
    }
    return false;
}

inline bool WaitQueue::isEmpty() const {
    return front == nullptr;
}

inline int WaitQueue::size() const {
    return count;
}

inline void WaitQueue::printIds() const {
    if (front == nullptr) {
        cout << "  (waitlist is empty)\n";
        return;
    }
    WaitNode* current = front;
    int position = 1;
    while (current != nullptr) {
        cout << "  " << position << ". student id " << current->studentId << "\n";
        current = current->next;
        position++;
    }
}

// ============================================================
//  3) LINKED STACK  ->  history of actions (LIFO) for "undo"
// ============================================================
enum ActionType {
    ACTION_REGISTER,   // student was registered in a course
    ACTION_WAITLIST,   // student was pushed to a waitlist
    ACTION_DROP        // student dropped a course
};

struct Action {
    ActionType type;
    int studentId;
    int courseCode;
};

struct ActionNode {
    Action data;
    ActionNode* next;
};

class ActionStack {
private:
    ActionNode* top;   // the newest action
    int count;

public:
    ActionStack();
    ~ActionStack();
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;

    void push(ActionType type, int studentId, int courseCode);
    bool pop(Action& out);      // false when there is nothing to undo
    bool isEmpty() const;
    int size() const;
};

inline ActionStack::ActionStack() : top(nullptr), count(0) {}

inline ActionStack::~ActionStack() {
    Action action;
    while (pop(action)) {
    }
}

inline void ActionStack::push(ActionType type, int studentId, int courseCode) {
    ActionNode* node = new ActionNode;
    node->data.type = type;
    node->data.studentId = studentId;
    node->data.courseCode = courseCode;
    node->next = top;          // the new node points to the old top
    top = node;                // and becomes the new top
    count++;
}

inline bool ActionStack::pop(Action& out) {
    if (top == nullptr) {
        return false;
    }
    ActionNode* temp = top;
    out = temp->data;          // copy the action to the caller
    top = top->next;
    delete temp;
    count--;
    return true;
}

inline bool ActionStack::isEmpty() const {
    return top == nullptr;
}

inline int ActionStack::size() const {
    return count;
}

#endif
