// ---------------------------------------------------------------
// OOP - Assignment 01 (Task 1)
// Rectangle class: length and height, with methods to enter the
// values, display them, and compute the perimeter and the area.
// Default constructor sets both attributes to zero.
// ---------------------------------------------------------------
#include <iostream>
using namespace std;

// Reads a number from the keyboard and keeps asking if the input is not a number.
static double readNumber(const char* label) {
    double value;
    cout << "  " << label;
    while (!(cin >> value)) {          // cin fails when the user types letters
        cin.clear();                   // clear the error state
        cin.ignore(1000, '\n');        // drop the bad line
        cout << "  Not a number, try again: ";
    }
    return value;
}

class Rectangle {
private:
    double length;      // member data
    double height;      // member data

public:
    Rectangle();                        // default constructor: 0 and 0
    Rectangle(double l, double h);      // constructor with values

    void readFromUser();                // let the user enter the attributes
    void display() const;               // print the attribute values
    double perimeter() const;           // 2 * (length + height)
    double area() const;                // length * height
};

// Default constructor: initialize the attributes to zero values.
Rectangle::Rectangle() {
    length = 0;
    height = 0;
}

// Constructor with values.
Rectangle::Rectangle(double l, double h) {
    length = l;
    height = h;
}

// Read the two attributes from the keyboard.
void Rectangle::readFromUser() {
    length = readNumber("Enter length: ");
    height = readNumber("Enter height: ");
}

// Display the values of the rectangle attributes.
void Rectangle::display() const {
    cout << "  length = " << length << " , height = " << height << endl;
}

// Perimeter = 2 * (length + height)
double Rectangle::perimeter() const {
    return 2 * (length + height);
}

// Area = length * height
double Rectangle::area() const {
    return length * height;
}

int main() {
    // Object 1: created with the default constructor, so it starts at 0 and 0.
    Rectangle r1;
    cout << "Rectangle 1 - values right after the default constructor:" << endl;
    r1.display();

    cout << "Rectangle 1 - enter its values:" << endl;
    r1.readFromUser();

    // Object 2: created the same way, then the user enters its values.
    Rectangle r2;
    cout << "Rectangle 2 - enter its values:" << endl;
    r2.readFromUser();

    cout << endl << "Rectangle 1:" << endl;
    r1.display();
    cout << "  perimeter = " << r1.perimeter() << endl;
    cout << "  area      = " << r1.area() << endl;

    cout << endl << "Rectangle 2:" << endl;
    r2.display();
    cout << "  perimeter = " << r2.perimeter() << endl;
    cout << "  area      = " << r2.area() << endl;

    return 0;
}
