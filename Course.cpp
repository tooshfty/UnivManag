#include "Course.h"



// good enough for now, can add extra features for handling students academic standing etc.
Course::Course(int code, const std::string& title, const std::string& instructor, int cap)
	: courseCode(code), courseTitle(title), instructorName(instructor), capacity(cap) {
	stuRoster = std::set<int>();






}



void Course::displayCourseInfo() const {

	std::cout << "..................................\n";
	std::cout << "Course Code: " << courseCode << std::endl;
	std::cout << "Course Title: " << courseTitle << std::endl;
	std::cout << "Instructor Name: " << instructorName << std::endl;
	std::cout << "Capacity: " << capacity << std::endl;
	std::cout << "..................................\n";
}
