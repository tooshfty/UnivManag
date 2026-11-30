#ifndef INTERFACE_H
#define INTERFACE_H

#include <list>
#include <map>
#include "StudentManagement.h"
#include "CourseManagement.h"

class Interface {

public:


	Interface();

	void runMenu();


	void displayHints()const;


	//these did in fact need to be const
	void buildStudent(StudentManagement& stuMan);
	void buildCourse(CourseManagement& courseMan);

	void findStudent(StudentManagement& stuMan, CourseManagement& courseMan);

	void registerStudent(StudentManagement& stuMan, CourseManagement& courseMan);
	
	void dropStudent(StudentManagement& stuMan, CourseManagement& courseMan);
	void removeCourse(StudentManagement& stuMan, CourseManagement& courseMan);
	std::string promptText(const std::string& message);
	int promptNum(const std::string& message, int minimum = 1);
	void findCourse(CourseManagement& courseMan, const StudentManagement& stuMan);


private:


	std::map<int, StudentManagement> stuManMap;
	std::map<int, CourseManagement> courseManMap;
	inline static int stuManCounter = 101;
	

	void addStudentManagement();

	void initialize(int stuManID);

	
};
#endif
