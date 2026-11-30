#ifndef COURSE_H
#define COURSE_H

#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <string>
#include <set>
#include <iostream>
#include <queue>

class Course {
public:
    Course(int code, const std::string& title, const std::string& instructor,
           int cap, int waitListCap);

    // enrollment and drop
    int enrollStudent(int studentID);
    int dropStudent(int studentID);

    // course display
    void displayCourseInfo() const;

    // course details
    int courseCode;
    int capacity;
    int waitListCap;
    std::string courseTitle;
    std::string instructorName;

    // roster and waitlist
    std::set<int> stuRoster;
    std::queue<int> waitList;
};

#endif
