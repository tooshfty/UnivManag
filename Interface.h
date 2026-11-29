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

private:


	std::map<int, StudentManagement> stuManMap;
	std::map<int, CourseManagement> courseManMap;
	inline static int stuManCounter = 101;
	inline static int courseManCounter = 101;

	void addStudentManagement();
	void addCourseManagement(;



};
#endif
