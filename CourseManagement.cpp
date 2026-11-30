#include "CourseManagement.h"
#include "StudentManagement.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <limits>
#include <filesystem>

CourseManagement::CourseManagement(int ID, std::string courseManName, std::string password) : courseManID(ID), courseManName(courseManName), courseManPassword(password) {
	// Constructor implementation (if needed)
}

// course records
void CourseManagement::addCourse(const std::string& courseTitle, const std::string& instructor, int maxStudents, int waitListCap) {

	Course newCourse(courseIDCounter, courseTitle, instructor, maxStudents, waitListCap);
	courseMap.emplace(courseIDCounter, newCourse);
	std::cout << "Course with code " << courseIDCounter << " has been added successfully.\n";
	courseIDCounter++;  // Increment the course code for the next course

}

void CourseManagement::updateCourse(int courseID, const std::string& title,
	const std::string& instructor) {
	auto course = courseMap.find(courseID);
	if (course == courseMap.end()) {
		std::cout << "Course not found.\n";
		return;
	}

	course->second.courseTitle = title;
	course->second.instructorName = instructor;
	std::cout << "Course updated.\n";
}

void CourseManagement::removeCourse(int courseID) {
	auto course = courseMap.find(courseID);
	if (course == courseMap.end()) {
		std::cout << "Course not found.\n";
		return;
	}

	if (!course->second.stuRoster.empty() || !course->second.waitList.empty()) {
		std::cout << "Drop enrolled and waitlisted students before removing the course.\n";
		return;
	}

	courseMap.erase(course);
	std::cout << "Course removed.\n";
}

// lookup and display
int CourseManagement::getCourseIDCounter() const {

	return courseIDCounter;
}

const std::map<int, Course>& CourseManagement::getCourseMap() const {

	return courseMap;

}

void CourseManagement::getCourse(int courseID, const StudentManagement& students) {

	auto it = courseMap.find(courseID);

	if (it != courseMap.end()) {
		std::cout << "\n----------Course found.----------\n";
		it->second.displayCourseInfo();
		std::cout << "Enrolled students:\n";
		const auto& studentMap = students.getStudentMap();

		for (int id : it->second.stuRoster) {
			auto student = studentMap.find(id);
			if (student != studentMap.end()) {
				const auto& [studentID, record] = *student;
				std::cout << studentID << " - " << record.getName() << '\n';
			}
		}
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

// enrollment operations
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
		logEnrollment(studentID, courseCode, "Enrolled");
	}
	else if (result == 2) {
		student->waitlistCourse(courseCode);
		logEnrollment(studentID, courseCode, "Waitlisted");
	}

}

void CourseManagement::dropStudent(StudentManagement& stuManager, int studentID, int courseCode) {

	Student* student = stuManager.findStudent(studentID);
	auto course = courseMap.find(courseCode);

	if (student == nullptr || course == courseMap.end()) {
		std::cout << "Student or course not found.\n";
		return;
	}

	Course& record = course->second;
	int result = record.dropStudent(studentID);
	if (result == 1) return;

	student->dropCourse(courseCode, result);
	logEnrollment(studentID, courseCode, result == 2 ? "Dropped" : "Left waitlist");

	if (result == 2 && !record.waitList.empty()) {
		int nextID = record.waitList.front();
		record.waitList.pop();

		Student* next = stuManager.findStudent(nextID);
		if (next != nullptr) {
			record.stuRoster.insert(nextID);
			next->dropCourse(courseCode, 3);
			next->addCourse(courseCode);
			logEnrollment(nextID, courseCode, "Promoted from waitlist");
			std::cout << "Student " << nextID << " promoted from waitlist.\n";
		}
	}
}

// csv files
void CourseManagement::loadCoursesFromFile(const std::string& filename) {
	std::ifstream file(filename);
	if (!file) {
		std::cout << "Unable to open " << filename << '\n';
		return;
	}

	std::string line;
	std::getline(file, line);  // Skip the header.
	int loaded = 0;

	auto readInt = [](const std::string& field, int& value) {
		std::istringstream input(field);
		char extra;
		return (input >> value) && !(input >> extra);
		};

	while (std::getline(file, line)) {
		std::istringstream row(line);
		std::string codeText, title, instructor, capacityText, waitlistText;
		if (!std::getline(row, codeText, ',') ||
			!std::getline(row, title, ',') ||
			!std::getline(row, instructor, ',') ||
			!std::getline(row, capacityText, ',') ||
			!std::getline(row, waitlistText)) {
			continue;
		}

		int code, capacity, waitlistCapacity;
		if (!readInt(codeText, code) || code <= 0 ||
			code == std::numeric_limits<int>::max() ||
			!readInt(capacityText, capacity) || capacity <= 0 ||
			!readInt(waitlistText, waitlistCapacity) || waitlistCapacity < 0) {
			continue;
		}

		const auto [it, inserted] = courseMap.try_emplace(
			code, code, title, instructor, capacity, waitlistCapacity);

		if (inserted) {
			++loaded;
			if (code >= courseIDCounter) {
				courseIDCounter = code + 1;
			}
		}
	}

	std::cout << loaded << " courses loaded successfully.\n";
}

void CourseManagement::saveCoursesToFile(const std::string& filename) const {
	for (const auto& [code, course] : courseMap) {
		if (course.courseTitle.find(',') != std::string::npos ||
			course.instructorName.find(',') != std::string::npos) {
			std::cout << "Remove commas from the title or instructor for course "
				<< code << " before saving.\n";
			return;
		}
	}

	const std::string tempName = filename + ".tmp";
	std::ofstream file(tempName);
	file << "code,course title,instructor,capacity,waitlist capacity\n";

	for (const auto& [code, course] : courseMap) {
		file << code << ',' << course.courseTitle << ','
			<< course.instructorName << ',' << course.capacity << ','
			<< course.waitListCap << '\n';
	}

	file.close();
	if (!file) {
		std::cout << "Unable to write the course CSV.\n";
		return;
	}

	std::error_code error;
	std::filesystem::rename(tempName, filename, error);
	if (error) {
		std::cout << "Unable to replace the course CSV: " << error.message() << '\n';
		return;
	}

	std::cout << "Courses saved to " << filename << '\n';
}

// logging helper
void CourseManagement::logEnrollment(int studentID, int courseCode,
	const std::string& action) {
	activityLog.push_back("Student " + std::to_string(studentID) +
		" | Course " + std::to_string(courseCode) +
		" | " + action);

	std::ofstream file("enrollment_log.txt", std::ios::app);
	if (!(file << activityLog.back() << '\n')) {
		std::cout << "Unable to write the enrollment log.\n";
	}
}
