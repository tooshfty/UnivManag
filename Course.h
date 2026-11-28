#ifndef COURSE_H
#define COURSE_H
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <string>
#include <set>
#include <iostream>
class Course {


public:

	int courseCode;

	int capacity;

	std::string courseTitle;
	
	std::string instructorName;

	std::set<int> stuRoster;


	Course(int code, const std::string& title, const std::string& instructor, int cap);

	void displayCourseInfo() const;

private:





};












#endif