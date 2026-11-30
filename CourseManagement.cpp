#include "CourseManagement.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

// CourseManagement constructor
CourseManagement::CourseManagement() {

}

CourseManagement::CourseManagement(int ID, std::string courseManName, std::string password) : courseManID(ID), courseManName(courseManName), courseManPassword(password) {
	// Constructor implementation (if needed)
}



void CourseManagement::addCourse(int courseCode, const std::string& courseTitle, const std::string& instructor, int maxStudents, int waitListCap) {

	if (courseMap.contains(courseCode)) {
		std::cout << "Course with code " << courseCode << " already exists.\n";
		return;
	}
	else {

	Course newCourse(courseCode, courseTitle, instructor, maxStudents, waitListCap);
	courseMap.emplace(courseCode, newCourse);
	std::cout << "Course with code " << courseCode << " has been added successfully.\n";

}
}


