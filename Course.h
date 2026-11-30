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
#include <queue>

class Course {


public:

	int courseCode;

	int capacity;
	int waitListCap;

	std::string courseTitle;
	
	std::string instructorName;

	std::set<int> stuRoster;
	std::queue<int> waitList;

	Course(int code, const std::string& title, const std::string& instructor, int cap,int waitListCap);

	void displayCourseInfo() const;

	int enrollStudent(int studentID);

	int dropStudent(int studentID);


private:

	



};












#endif