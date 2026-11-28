#ifndef COURSEMANAGEMENT_H
#define COURSEMANAGEMENT_H
#include "Course.h"
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <string>
#include <map>

class CourseManagement {


public:

	int courseCode;

	std::string courseTitle;

	std::string instructorName;

	std::map<std::string, Course> courseMap;


	CourseManagement(int code, const std::string& title, const std::string& instructor);


private:





};












#endif