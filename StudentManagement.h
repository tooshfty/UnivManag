#ifndef StudentManagement_H
#define StudentManagement_H
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <IOstream>
#include <map>

// StudentManagement class definition
class StudentManagement {

private:
   
	// map has key value pair, key is studentID, value is Student object 
   std::map<int, Student> studentMap;

   // counter to keep track of the next available student ID
   int counter;


public:

    StudentManagement();

	void addStudent(const std::string& name);

	int getCounter();

	void displayStudents(const std::map<int, Student>& stuMap);

	void displayHints();

	const std::map<int, Student>& getStudentMap() const;
};














#endif