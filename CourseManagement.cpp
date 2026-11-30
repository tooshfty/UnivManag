#include "CourseManagement.h"
#include "StudentManagement.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>


CourseManagement::CourseManagement(int ID, std::string courseManName, std::string password) : courseManID(ID), courseManName(courseManName), courseManPassword(password) {
	// Constructor implementation (if needed)
}



void CourseManagement::addCourse(const std::string& courseTitle, const std::string& instructor, int maxStudents, int waitListCap) {


	Course newCourse(courseIDCounter, courseTitle, instructor, maxStudents, waitListCap);
	courseMap.emplace(courseIDCounter, newCourse);
	std::cout << "Course with code " << courseIDCounter << " has been added successfully.\n";
	courseIDCounter++;  // Increment the course code for the next course

}



void CourseManagement::enrollStudent(StudentManagement& stuManager, int studentID, int courseCode) {

	Student* student = stuManager.findStudent(studentID);
	auto course = courseMap.find(courseCode);

	if (student == nullptr || course == courseMap.end()) {
		std::cout << "Student or course not found.\n";
		return;
	}

	const int result = course->second.enrollStudent(studentID);

	if (result == 1) {
		student->addCourse(courseCode);
	}
	else if (result == 2) {
		student->waitlistCourse(courseCode);
	}

}

void CourseManagement::dropStudent(StudentManagement& stuManager, int studentID, int courseCode) {

	Student* student = stuManager.findStudent(studentID);
	auto course = courseMap.find(courseCode);

	if (student == nullptr || course == courseMap.end()) {
		std::cout << "Student or course not found.\n";
		return;
	}
	
	student->dropCourse(courseCode, course->second.dropStudent(studentID));
}


int CourseManagement::getCourseIDCounter() const {

	
	return courseIDCounter;
}


const std::map<int, Course>& CourseManagement::getCourseMap() const {

	return courseMap;

}

void CourseManagement::getCourse(int courseID) {

	auto it = courseMap.find(courseID);

	if (it != courseMap.end()) {
		std::cout << "\n----------Course found.----------\n";
		it->second.displayCourseInfo();
		std::cout << "\n--------------end-----------------\n";
	}
	else {
		std::cout << "Course with ID: " << courseID << " not found.\n";
	}

}


void CourseManagement::displayCourses(const std::map<int, Course>& courseMap) const {

	std::cout << "..................................\n";
	// ternary more elegant for basic if else
	std::cout << ((courseMap.empty()) ?
		"......No courses to display......\n..................................\n" :
		".......Displaying Courses........\n");


	for (const auto& [id, Course] : courseMap) {
		Course.displayCourseInfo();
		//std::cout << "..................................\n";
	}
	std::cout << "...............end................\n";
	std::cout << "..................................\n";
}

void CourseManagement::removeCourse(int courseID) {

	if (!courseMap.contains(courseID)) {
		std::cout << "No course with this ID exists, no changes.";
	}
	else {
		courseMap.erase(courseID);
		std::cout << "Course has been removed.";
	}
}

// Record student enrollment activity
void CourseManagement::logEnrollment(int studentID, int courseCode,
	const std::string& action) {

    std::ofstream logFile("enrollment_log.txt", std::ios::app);

    if (!logFile.is_open()) {
        std::cout << "Unable to open enrollment log.\n";
        return;
    }

    logFile << "Student " << studentID
            << " | Course " << courseCode
            << " | " << action << std::endl;

    logFile.close();
}
