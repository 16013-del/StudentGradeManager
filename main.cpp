
#include <iostream>
#include <map>
#include <string>
#include <stdexcept>
using namespace std;

class Student {
public:
    string roll, name;
    double marks;

    Student(string r, string n, double m) {
        if (m < 0 || m > 100)
            throw invalid_argument("Invalid marks!");

        roll = r;
        name = n;
        marks = m;
    }

    char grade() const {
        if (marks >= 80) return 'A';
        if (marks >= 70) return 'B';
        if (marks >= 60) return 'C';
        if (marks >= 50) return 'D';
        return 'F';
    }
};

class GradeBook {
    map<string, Student> students;

public:
    void add(Student s) {
        if (!students.emplace(s.roll, s).second)
            throw invalid_argument("Roll number already exists!");
    }

    void search(string roll) {
        auto it = students.find(roll);

        if (it != students.end()) {
            cout << "Name: " << it->second.name << endl;
            cout << "Marks: " << it->second.marks << endl;
            cout << "Grade: " << it->second.grade() << endl;
        } else {
            cout << "Student not found!" << endl;
        }
    }

    void average() {
        if (students.empty()) {
            cout << "No students available!" << endl;
            return;
        }

        double total = 0;

        for (auto &s : students)
            total += s.second.marks;

        cout << "Class Average: "
             << total / students.size() << endl;
    }
};

int main() {
    GradeBook book;
    int choice;

    do {
        cout << "\n===== STUDENT GRADE MANAGER =====";
        cout << "\n1. Add Student";
        cout << "\n2. Search Student";
        cout << "\n3. Class Average";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        try {
            if (choice == 1) {
                string roll, name;
                double marks;

                cout << "Enter Roll Number: ";
                cin >> roll;

                cout << "Enter Name: ";
                cin.ignore();
                getline(cin, name);

                cout << "Enter Marks: ";
                cin >> marks;

                book.add(Student(roll, name, marks));
                cout << "Student added successfully!";
            }
            else if (choice == 2) {
                string roll;
                cout << "Enter Roll Number: ";
                cin >> roll;
                book.search(roll);
            }
            else if (choice == 3) {
                book.average();
            }
            else if (choice == 4) {
                cout << "Program ended.";
            }
            else {
                cout << "Invalid choice!";
            }
        }
        catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 4);

    return 0;
}
