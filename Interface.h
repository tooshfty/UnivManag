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


	//both of these may need to be const need to dblcheck
	void buildStudent(StudentManagement stuMan);

	void findStudent(StudentManagement stuMan);

private:


	std::map<int, StudentManagement> stuManMap;
	std::map<int, CourseManagement> courseManMap;
	inline static int stuManCounter = 101;
	

	void addStudentManagement();
	void addCourseManagement();

	void initialize(int stuManID);

};
#endif
