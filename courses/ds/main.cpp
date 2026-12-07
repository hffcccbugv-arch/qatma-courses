// ============================================================
//  main.cpp
//  Student Course Registration System
//  Data Structures course project
//  ------------------------------------------------------------
//  This file is only the interface: it shows the menu, reads
//  what the user types, and calls the system functions.
//  The logic is in registration.h, the data structures in
//  data_structures.h.
// ============================================================

#include <iostream>
#include <string>
#include <limits>
#include "registration.h"

using namespace std;

// Prints the main menu.
void printMenu() {
    cout << "\n=========== COURSE REGISTRATION SYSTEM ===========\n";
    cout << " 1. Add a student\n";
    cout << " 2. Delete a student\n";
    cout << " 3. Show all students\n";
    cout << " 4. Register a student in a course\n";
    cout << " 5. Drop a course\n";
    cout << " 6. Show all courses\n";
    cout << " 7. Show a course waitlist\n";
    cout << " 8. Process a course waitlist\n";
    cout << " 9. Undo last action\n";
    cout << " 0. Exit\n";
    cout << "==================================================\n";
}

// Reads one integer and keeps asking until the user types a number.
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        cin.clear();                                         // clear the error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // drop the bad line
        cout << "  Please type a number.\n";
    }
}

// Reads one full line of text (a name can contain spaces).
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // drop the Enter left by the last number
    getline(cin, line);
    return line;
}

int main() {
    RegistrationSystem reg;    // builds the courses and the empty structures
    string message;            // every action writes its result here
    bool running = true;

    cout << "Student Course Registration System\n";
    cout << "(Linked List + Queue + Stack)\n";

    while (running) {
        printMenu();
        int choice = readInt("Your choice: ");
        cout << "\n";

        switch (choice) {
        case 1: {
            int id = readInt("  Student id: ");
            string name = readLine("  Student name: ");
            reg.addStudent(id, name, message);
            cout << "  " << message << "\n";
            break;
        }
        case 2: {
            int id = readInt("  Student id to delete: ");
            reg.deleteStudent(id, message);
            cout << "  " << message << "\n";
            break;
        }
        case 3:
            reg.showStudents();
            break;
        case 4: {
            int id = readInt("  Student id: ");
            int code = readInt("  Course code: ");
            reg.registerStudent(id, code, message);
            cout << "  " << message << "\n";
            break;
        }
        case 5: {
            int id = readInt("  Student id: ");
            int code = readInt("  Course code: ");
            reg.dropCourse(id, code, message);
            cout << "  " << message << "\n";
            break;
        }
        case 6:
            reg.showCourses();
            break;
        case 7: {
            int code = readInt("  Course code: ");
            reg.showWaitlist(code);
            break;
        }
        case 8: {
            int code = readInt("  Course code: ");
            reg.processWaitlist(code, message);
            cout << "  " << message << "\n";
            break;
        }
        case 9:
            reg.undoLast(message);
            cout << "  " << message << "\n";
            break;
        case 0:
            running = false;
            cout << "Good bye.\n";
            break;
        default:
            cout << "  Unknown choice. Type a number from 0 to 9.\n";
        }
    }
    return 0;
}
