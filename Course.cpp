#include "Course.h"



// good enough for now, can add extra features for handling students academic standing etc.
Course::Course(int code, const std::string& title, const std::string& instructor, int cap, int waitListCap)
	: courseCode(code), courseTitle(title), instructorName(instructor), capacity(cap), waitListCap(waitListCap) {
	stuRoster = std::set<int>();
	waitList = std::set<int>();


}



void Course::displayCourseInfo() const {

	std::cout << "..................................\n";
	std::cout << "Course Code: " << courseCode << std::endl;
	std::cout << "Course Title: " << courseTitle << std::endl;
	std::cout << "Instructor Name: " << instructorName << std::endl;
	std::cout << "Capacity: " << capacity << std::endl;
	std::cout << "Wait List Capacity: " << waitListCap << std::endl;
	std::cout << "..................................\n";
}


//can implement checking for academic standing later
void Course::enrollStudent(int studentID) {

	if(!stuRoster.contains(studentID)&& stuRoster.size() < capacity) {
		stuRoster.insert(studentID);
		std::cout << "Student has been enrolled in the course.\n";
	}
	else if (!stuRoster.contains(studentID) && stuRoster.size() == capacity && waitList.size() < waitListCap) {
		waitList.insert(studentID);
		std::cout << "Student has been added to the wait list.\n";
	}
	else {
		std::cout << "Student is already enrolled or wait list is full.\n";
	}
}