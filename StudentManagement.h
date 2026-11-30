#ifndef StudentManagement_H
#define StudentManagement_H
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <iostream>
#include <map>


class CourseManagement; //literally always smh


class StudentManagement {


public: 

	
	Student::StudentYear StuYear;

    StudentManagement(int ID,std::string stuManName,std::string password);

	void addStudent(const std::string& name, Student::StudentYear StuYear);

	int getCounter();

	void displayStudents(const std::map<int, Student>& stuMap, const CourseManagement& courseMan);

	const std::map<int, Student>& getStudentMap() const;
	
	void getStudent(int stuID, const CourseManagement& courseMan);

	void determineCounter();

	Student* findStudent(int stuID);

// Load existing students from a CSV file
void loadStudentsFromFile(const std::string& filename);



	void renameStudent(int id, const std::string& name);
	void removeStudent(int id);
	void saveStudentsToFile(const std::string& filename) const;

private:

	// map has key value pair, key is studentID, value is Student object 
	std::map<int, Student> studentMap;

	// counter to keep track of the next available student ID
	// Shared by all instances, hidden from outside modification
	int counter = 1001; 
	
	std::string stuManName;

	int stuManID;

	std::string stuManPassword;


};














#endif
