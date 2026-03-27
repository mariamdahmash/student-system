#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <fstream>
#include "Student.h"

using namespace std;


void saveToFile(vector<Student>& students) {
    ofstream file("students.txt");

    for (auto& s : students) {
        file << s.getId() << "- " << s.getName() << "," << s.getGpa() << "\n";
    }

    file.close();
}

Student* findStudent(vector<Student>& students, int id) {
    for (auto& s : students) {
        if (s.getId() == id)
            return &s;
    }
    return nullptr;
}

bool compareGPA(const Student& a, const Student& b) {
    return a.getGpa() > b.getGpa();
}

int main() {
    vector<Student> students;
    int choice;

    do {
        cout << "\n_________ MENU _________\n";
        cout << "1. Add Student\n";
        cout << "2. Remove Student\n";
        cout << "3. Search Student\n";
        cout << "4. Display All Students\n";
        cout << "5. Enroll Student in Course\n";
        cout << "6. Show Student Courses\n";
        cout << "7. Sort Students by GPA\n";
        cout << "8. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        //  Add Student 
        if (choice == 1) {
            int id;
            string name;
            double gpa;

            cout << "Enter ID: ";
            cin >> id;

            if (findStudent(students, id) != nullptr) {
                cout << "\n ID already exists!\n";
                continue;
            }

            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter GPA: ";
            cin >> gpa;

            if (gpa < 0 || gpa > 4) {
                cout << "\n Invalid GPA!\n";
                continue;
            }

            students.push_back(Student(id, name, gpa));
            cout << "\n Student added successfully.\n";

            saveToFile(students); 
        }

        //  Remove Student 
        else if (choice == 2) {
            int id;
            cout << "\n Enter ID: ";
            cin >> id;

            auto it = remove_if(students.begin(), students.end(),
                [id](Student s) { return s.getId() == id; });

            if (it != students.end()) {
                students.erase(it, students.end());
                cout << "\n Student removed.\n";

                saveToFile(students); 
            }
            else {
                cout << "\n Student not found.\n";
            }
        }

        //  Search Student 
        else if (choice == 3) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            Student* s = findStudent(students, id);

            if (s != nullptr)
                s->display();
            else
                cout << "\n Student not found.\n";
        }

        //  Display All 
        else if (choice == 4) {
            if (students.empty()) {
                cout << "\n No students available.\n";
                continue;
            }

            for (auto s : students)
                s.display();
        }

        //  Enroll Course 
        else if (choice == 5) {
            int id;
            string code, name;
            int hours;

            cout << "Enter Student ID: ";
            cin >> id;

            Student* s = findStudent(students, id);

            if (s == nullptr) {
                cout << "\nStudent not found.\n";
                continue;
            }

            cout << "Enter Course Code: ";
            cin >> code;

            cout << "Enter Course Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter Hours: ";
            cin >> hours;

            s->addCourse(code, name, hours);

            saveToFile(students); 
        }

        //  Show Courses 
        else if (choice == 6) {
            int id;
            cout << "Enter Student ID: ";
            cin >> id;

            Student* s = findStudent(students, id);

            if (s != nullptr)
                s->showCourses();
            else
                cout << "\nStudent not found.\n";
        }

        // Sort Students 
        else if (choice == 7) {
           sort(students.begin(), students.end(), compareGPA);
           cout << "Students sorted by GPA.\n";

           for (auto s : students)
                s.display();
        }

    } while (choice != 8);

    return 0;
}