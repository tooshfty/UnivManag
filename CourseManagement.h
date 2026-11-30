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

	

	std::map<int, Course> courseMap;


	CourseManagement(int ID, std::string courseManName, std::string password);

	void addCourse(int courseCode, const std::string& courseTitle, const std::string& instructor,  int maxStudents, int waitListCap);


// Load existing courses from a CSV file
    void loadCoursesFromFile(const std::string& filename);

private:

	std::string courseManName;

	int courseManID;

	std::string courseManPassword;





};

#endif

