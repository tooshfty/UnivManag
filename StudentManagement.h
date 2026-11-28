#ifndef StudentManagement_H
#define StudentManagement_H
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <iostream>
#include <map>


class StudentManagement {

	enum StudentGroup {
		Freshman,   // 0
		Sophomore, // 1
		Junior,   // 2
		Senior,  // 3
		Master  // 4
	};
	

private:
   
   StudentGroup stuGroup;

	// map has key value pair, key is studentID, value is Student object 
   std::map<int, Student> studentMap;

   // counter to keep track of the next available student ID
   int counter;
   
   


public: 

	
	StudentYear StuYear;

    StudentManagement(StudentGroup stuGroup);

	void addStudent(const std::string& name, StudentYear StuYear);

	int getCounter();

	void displayStudents(const std::map<int, Student>& stuMap);

	void displayHints();

	const std::map<int, Student>& getStudentMap() const;
	
	void getStudent(int stuID);

	void determineCounter(StudentGroup stuGroup) ;


	
};














#endif