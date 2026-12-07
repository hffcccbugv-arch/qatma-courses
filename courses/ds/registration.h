// ============================================================
//  registration.h
//  The logic of the system: courses, registration, drop, undo.
//  It uses the three data structures from data_structures.h.
// ============================================================
#ifndef REGISTRATION_H
#define REGISTRATION_H

#include <iostream>
#include <string>
#include "data_structures.h"

using namespace std;

const int MAX_COURSES = 5;    // the system has a fixed number of courses
const int MAX_SEATS   = 30;   // biggest capacity a course can have

struct Course {
    int code;                    // course number, e.g. 101
    string title;                // course name
    int capacity;                // how many students fit
    int enrolledCount;           // how many are registered now
    int enrolledIds[MAX_SEATS];  // ids of the registered students
    WaitQueue waitlist;          // students waiting for a free seat
};

class RegistrationSystem {
private:
    StudentList students;        // LINKED LIST of all students
    Course courses[MAX_COURSES]; // fixed array of courses
    int courseCount;
    ActionStack history;         // STACK of the last actions (for undo)

    Course* findCourse(int code);
    int enrolledIndex(const Course& course, int studentId) const;
    void enrollDirect(Course& course, int studentId);
    void unenrollDirect(Course& course, int studentId);
    void removeStudentFromEverything(int studentId);
    void seedCourses();

public:
    RegistrationSystem();

    bool addStudent(int id, const string& name, string& message);
    bool deleteStudent(int id, string& message);
    bool registerStudent(int studentId, int courseCode, string& message);
    bool dropCourse(int studentId, int courseCode, string& message);
    bool processWaitlist(int courseCode, string& message);
    bool undoLast(string& message);
    void showStudents() const;
    void showCourses() const;
    void showWaitlist(int courseCode) const;
    bool hasCourse(int code) const;
};

// Fills the five courses the system works with.
inline void RegistrationSystem::seedCourses() {
    courses[0].code = 101; courses[0].title = "Programming Fundamentals"; courses[0].capacity = 3;
    courses[1].code = 102; courses[1].title = "Data Structures";          courses[1].capacity = 3;
    courses[2].code = 103; courses[2].title = "Databases";                courses[2].capacity = 2;
    courses[3].code = 104; courses[3].title = "Computer Networks";        courses[3].capacity = 3;
    courses[4].code = 105; courses[4].title = "Web Development";          courses[4].capacity = 2;
    for (int i = 0; i < MAX_COURSES; i++) {
        courses[i].enrolledCount = 0;
    }
    courseCount = MAX_COURSES;
}

inline RegistrationSystem::RegistrationSystem() {
    seedCourses();
}

// Finds a course by its code. nullptr when the code is wrong.
inline Course* RegistrationSystem::findCourse(int code) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].code == code) {
            return &courses[i];
        }
    }
    return nullptr;
}

inline bool RegistrationSystem::hasCourse(int code) const {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].code == code) {
            return true;
        }
    }
    return false;
}

// Position of the student inside the course array, or -1 if not registered.
inline int RegistrationSystem::enrolledIndex(const Course& course, int studentId) const {
    for (int i = 0; i < course.enrolledCount; i++) {
        if (course.enrolledIds[i] == studentId) {
            return i;
        }
    }
    return -1;
}

// Adds a student to the course without touching the history.
inline void RegistrationSystem::enrollDirect(Course& course, int studentId) {
    course.enrolledIds[course.enrolledCount] = studentId;
    course.enrolledCount++;
}

// Removes a student from the course and closes the gap in the array.
inline void RegistrationSystem::unenrollDirect(Course& course, int studentId) {
    int index = enrolledIndex(course, studentId);
    if (index == -1) {
        return;
    }
    for (int i = index; i < course.enrolledCount - 1; i++) {
        course.enrolledIds[i] = course.enrolledIds[i + 1];
    }
    course.enrolledCount--;
}

// When a student is deleted we also clear him from every course and waitlist.
inline void RegistrationSystem::removeStudentFromEverything(int studentId) {
    for (int i = 0; i < courseCount; i++) {
        unenrollDirect(courses[i], studentId);
        courses[i].waitlist.removeById(studentId);
    }
}

// ---------- 1) add a student to the linked list ----------
inline bool RegistrationSystem::addStudent(int id, const string& name, string& message) {
    if (name.empty()) {
        message = "The name cannot be empty.";
        return false;
    }
    if (!students.addStudent(id, name)) {
        message = "There is already a student with id " + to_string(id) + ".";
        return false;
    }
    message = name + " added to the student list.";
    return true;
}

// ---------- 2) delete a student ----------
inline bool RegistrationSystem::deleteStudent(int id, string& message) {
    if (!students.removeStudent(id)) {
        message = "No student with id " + to_string(id) + ".";
        return false;
    }
    removeStudentFromEverything(id);
    message = "Student " + to_string(id) + " deleted from the list and from all courses.";
    return true;
}

// ---------- 4) register a student in a course ----------
inline bool RegistrationSystem::registerStudent(int studentId, int courseCode, string& message) {
    Student* student = students.findStudent(studentId);
    if (student == nullptr) {
        message = "Student " + to_string(studentId) + " is not in the list. Add the student first.";
        return false;
    }
    Course* course = findCourse(courseCode);
    if (course == nullptr) {
        message = "Course " + to_string(courseCode) + " does not exist.";
        return false;
    }
    if (enrolledIndex(*course, studentId) != -1) {
        message = student->name + " is already registered in " + course->title + ".";
        return false;
    }
    if (course->waitlist.contains(studentId)) {
        message = student->name + " is already on the waitlist of " + course->title + ".";
        return false;
    }
    if (course->enrolledCount < course->capacity) {
        enrollDirect(*course, studentId);
        history.push(ACTION_REGISTER, studentId, courseCode);
        message = student->name + " registered in " + course->title + ".";
        return true;
    }
    course->waitlist.enqueue(studentId);
    history.push(ACTION_WAITLIST, studentId, courseCode);
    message = course->title + " is full. " + student->name
            + " added to the waitlist, position "
            + to_string(course->waitlist.size()) + ".";
    return true;
}

// ---------- 5) drop a course ----------
inline bool RegistrationSystem::dropCourse(int studentId, int courseCode, string& message) {
    Student* student = students.findStudent(studentId);
    if (student == nullptr) {
        message = "Student " + to_string(studentId) + " is not in the list.";
        return false;
    }
    Course* course = findCourse(courseCode);
    if (course == nullptr) {
        message = "Course " + to_string(courseCode) + " does not exist.";
        return false;
    }
    if (enrolledIndex(*course, studentId) == -1) {
        message = student->name + " is not registered in " + course->title + ".";
        return false;
    }
    unenrollDirect(*course, studentId);
    history.push(ACTION_DROP, studentId, courseCode);
    message = student->name + " dropped " + course->title
            + ". Use option 8 to give the free seat to the waitlist.";
    return true;
}

// ---------- 8) give free seats to the students in the waitlist ----------
inline bool RegistrationSystem::processWaitlist(int courseCode, string& message) {
    Course* course = findCourse(courseCode);
    if (course == nullptr) {
        message = "Course " + to_string(courseCode) + " does not exist.";
        return false;
    }
    if (course->waitlist.isEmpty()) {
        message = "The waitlist of " + course->title + " is empty.";
        return false;
    }
    if (course->enrolledCount >= course->capacity) {
        message = course->title + " is still full. Drop a student first.";
        return false;
    }
    int moved = 0;
    string names = "";
    while (!course->waitlist.isEmpty() && course->enrolledCount < course->capacity) {
        int id = course->waitlist.dequeue();      // first in, first out
        enrollDirect(*course, id);
        history.push(ACTION_REGISTER, id, courseCode);
        Student* student = students.findStudent(id);
        names += (student != nullptr) ? student->name : ("id " + to_string(id));
        names += " ";
        moved++;
    }
    message = "Moved " + to_string(moved) + " student(s) into " + course->title + ": " + names;
    return true;
}

// ---------- 9) undo the last action ----------
inline bool RegistrationSystem::undoLast(string& message) {
    Action action;
    if (!history.pop(action)) {
        message = "Nothing to undo.";
        return false;
    }
    Course* course = findCourse(action.courseCode);
    if (course == nullptr) {
        message = "Undo skipped: that course does not exist any more.";
        return false;
    }
    Student* student = students.findStudent(action.studentId);
    string who = (student != nullptr) ? student->name : ("Student " + to_string(action.studentId));
    string where = course->title;

    if (action.type == ACTION_REGISTER) {
        if (enrolledIndex(*course, action.studentId) == -1) {
            message = "Undo skipped: " + who + " is not registered in " + where + " any more.";
            return false;
        }
        unenrollDirect(*course, action.studentId);
        message = "Undo: removed " + who + " from " + where + ".";
        return true;
    }
    if (action.type == ACTION_WAITLIST) {
        if (!course->waitlist.removeById(action.studentId)) {
            message = "Undo skipped: " + who + " is not on the waitlist any more.";
            return false;
        }
        message = "Undo: removed " + who + " from the waitlist of " + where + ".";
        return true;
    }
    // ACTION_DROP -> put the student back in the course
    if (enrolledIndex(*course, action.studentId) != -1) {
        message = "Undo skipped: " + who + " is already registered in " + where + ".";
        return false;
    }
    if (course->enrolledCount >= course->capacity) {
        message = "Undo failed: " + where + " is full again, there is no free seat.";
        return false;
    }
    enrollDirect(*course, action.studentId);
    message = "Undo: registered " + who + " back in " + where + ".";
    return true;
}

// ---------- printing helpers ----------
inline void RegistrationSystem::showStudents() const {
    cout << "Students in the linked list (" << students.size() << "):\n";
    students.printAll();
}

inline void RegistrationSystem::showCourses() const {
    cout << "  " << left << setw(8) << "Code" << setw(26) << "Course"
         << setw(10) << "Seats" << setw(10) << "Waiting" << "\n";
    cout << "  " << string(54, '-') << "\n";
    for (int i = 0; i < courseCount; i++) {
        cout << "  " << left << setw(8) << courses[i].code
             << setw(26) << courses[i].title
             << setw(10) << (to_string(courses[i].enrolledCount) + "/" + to_string(courses[i].capacity))
             << setw(10) << courses[i].waitlist.size() << "\n";
    }
}

inline void RegistrationSystem::showWaitlist(int courseCode) const {
    Course* course = const_cast<RegistrationSystem*>(this)->findCourse(courseCode);
    if (course == nullptr) {
        cout << "  Course " << courseCode << " does not exist.\n";
        return;
    }
    cout << "  Waitlist of " << course->title << " (first come, first served):\n";
    course->waitlist.printIds();
}

#endif
