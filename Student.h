#pragma once
#include "Person.h"
#include <iostream>
#include <string>
#include <set>

using namespace std;

class Student : public Person {
private:
    int id;
    double gpa;

    struct Course {
        string code;
        string name;
        int hours;

        bool operator<(const Course& other) const {
            return code < other.code;
        }

        void display() const {
            cout << code << " - " << name << " (" << hours << " hrs)" << endl;
        }
    };
    set<Course> courses;

public:
    Student(int i, string n, double g)  {
        id = i;
        name = n;
        gpa = g;
    }

    int getId() const {
        return id;
    }

    double getGpa() const {
        return gpa;
    }

    void display() {
        cout << "ID: " << id << " - Name: " << name << " , GPA: " << gpa << endl;
    }

    void addCourse(string code, string name, int hours) {
        Course c{ code, name, hours };

        auto result = courses.insert(c);

        if (!result.second)
            cout << "Course already exists!\n";
        else
            cout << "Course added successfully.\n";
    }

    void showCourses() {
        if (courses.empty()) {
            cout << "No courses enrolled.\n";
            return;
        }

        for (auto c : courses)
            c.display();
    }

};