#include "CourseManagement.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

// CourseManagement constructor
CourseManagement::CourseManagement() {

}

// Load existing courses from a CSV file
void CourseManagement::loadCoursesFromFile(const std::string& filename)
