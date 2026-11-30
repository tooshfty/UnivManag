#ifndef COURSEMANAGEMENT_H
#define COURSEMANAGEMENT_H
#include "Course.h"
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <string>
#include <map>
#include <deque>

class StudentManagement;

class CourseManagement {


public:

	

	std::map<int, Course> courseMap;


	CourseManagement(int ID, std::string courseManName, std::string password);

	void addCourse(const std::string& courseTitle, const std::string& instructor,  int maxStudents, int waitListCap);


	// Load existing courses from a CSV file
    void loadCoursesFromFile(const std::string& filename);


	void enrollStudent(StudentManagement& stuManager, int studentID, int courseCode);
	void dropStudent(StudentManagement& stuManager, int studentID, int courseCode);
	int getCourseIDCounter() const;

	const std::map<int, Course>& getCourseMap() const;
	void displayCourses(const std::map<int, Course>& courseMap) const;

	void removeCourse(int courseID);
	void getCourse(int courseID, const StudentManagement& students);
	void updateCourse(int courseID, const std::string& title,
		const std::string& instructor);

	void saveCoursesToFile(const std::string& filename) const;


private:

	std::string courseManName;

	int courseManID;

	std::string courseManPassword;

	int courseIDCounter = 1001;

// Record student enrollment activity
	void logEnrollment(int studentID, int courseCode,
    const std::string& action);


	std::deque<std::string> activityLog;

};

#endif

