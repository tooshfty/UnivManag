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

//int return over bool because 3 options means we can look for specific values to indicate the status.
//can implement checking for academic standing later
int Course::enrollStudent(int studentID) {

	if (waitList.contains(studentID)) {
		std::cout << "Student is already on the waitlist.\n";
		return 3;
	}




	if(!stuRoster.contains(studentID)&& stuRoster.size() < capacity) {
		stuRoster.insert(studentID);
		std::cout << "Student has been enrolled in the course.\n";
		return 1;
	}
	else if (!stuRoster.contains(studentID) && stuRoster.size() == capacity && waitList.size() < waitListCap) {
		waitList.insert(studentID);
		std::cout << "Student has been added to the wait list.\n";
		return 2;
	}
	else {
		std::cout << "Student is already enrolled or wait list is full.\n";
		return 3;
	}
}


int Course::dropStudent(int studentID) {
	if (stuRoster.erase(studentID) != 0) {
		std::cout << "Student has been dropped from roster.\n";
		return 2;
	}

	if (waitList.erase(studentID) != 0) {
		std::cout << "Student has been dropped from waitlist.\n";
		return 3;
	}

	std::cout << "Student not found on the roster or waitlist.\n";
	return 1;
}


