#ifndef STUDENT_H
#define STUDENT_H
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <IOstream>



// Student class definition
class Student {

private:
    std::string fullName;
    int studentID;
    std::list<std::string> courses;



public:
    Student(int idNum,const std::string& name);


    void displayInfo() const;

    void getCourses();
};

#endif 