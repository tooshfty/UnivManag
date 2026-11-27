#include "Student.h"
#include <iostream>
#include <random>


Student::Student(int idNum, const std::string& name) {
    fullName = name;
    studentID = idNum;
    courses = std::list <std::string>();
  
}

void Student::displayInfo() const {


    std::cout << "Name: " << fullName << std::endl;
    std::cout << "ID: " << studentID << std::endl;
    const auto& getCourses();

}


void Student::getCourses() {
    for (const auto& course : courses) {
        std::cout << course << " ";
    }

}

