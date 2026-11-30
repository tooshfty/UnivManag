#ifndef INTERFACE_H
#define INTERFACE_H

#include <list>
#include <map>
#include "StudentManagement.h"
#include "CourseManagement.h"

class Interface {
public:
    Interface();

    // main menu
    void runMenu();
    void displayHints()const;

    // student and course commands
    void buildStudent(StudentManagement& stuMan);
    void findStudent(StudentManagement& stuMan, CourseManagement& courseMan);
    void buildCourse(CourseManagement& courseMan);
    void findCourse(CourseManagement& courseMan, const StudentManagement& stuMan);
    void removeCourse(StudentManagement& stuMan, CourseManagement& courseMan);

    // enrollment commands
    void registerStudent(StudentManagement& stuMan, CourseManagement& courseMan);
    void dropStudent(StudentManagement& stuMan, CourseManagement& courseMan);

    // input helpers
    std::string promptText(const std::string& message);
    int promptNum(const std::string& message, int minimum = 1);

private:
    // manager setup
    void addStudentManagement();
    void initialize(int stuManID);

    // manager records and next manager id
    std::map<int, StudentManagement> stuManMap;
    std::map<int, CourseManagement> courseManMap;
    inline static int stuManCounter = 101;
};

#endif
