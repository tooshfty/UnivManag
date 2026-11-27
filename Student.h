#ifndef STUDENT_H
#define STUDENT_H
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
// Student class definition
class Student {
private:
    std::string fullName;
    int studentID;
    std::list<std::string> courses;



    // considering placing these in management to have 
    std::list<std::int> stuIDS;
    int genID();

public:
    Student(const std::string& n, const std::list<std::string>& c);
    void displayInfo() const;
};

#endif 