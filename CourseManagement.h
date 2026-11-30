#ifndef COURSEMANAGEMENT_H
#define COURSEMANAGEMENT_H
#include "Course.h"
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <string>
#include <map>

class CourseManagement {


public:

	std::map<std::string, Course> courseMap;

	CourseManagement();

// Load existing courses from a CSV file
    void loadCoursesFromFile(const std::string& filename);

private:





};

#endif










#endif
