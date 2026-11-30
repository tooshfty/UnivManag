#include "Student.h"
#include "StudentManagement.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <iostream>
#include <map>


// need to start workin on setup being input driven so objects are a bit more dynamic
//ID will need a little more work, i want to make sure it is unique and not easily duplicated
StudentManagement::StudentManagement(int ID, std::string stuManName, std::string password) : stuManID(ID), stuManName(stuManName), stuManPassword(password) {
	

}

void StudentManagement::addStudent(const std::string& name, Student::StudentYear StuYear) {
	
	//temp student to add to map, student id will equal counter so it should be difficult to duplicate
	//might need to create the student somewhere else, this is fine for now i guess.
	Student tempStu(counter, name,StuYear);
	studentMap.emplace(counter, tempStu);

	//increment counter so next student automatically has legal iD value
	++counter;
	

}

int StudentManagement::getCounter() {
	return counter;
}

const std::map<int, Student>& StudentManagement::getStudentMap() const {
	return studentMap;
}

void StudentManagement::displayStudents(const std::map<int, Student>& stuMap) {

	std::cout << "..................................\n";
	// ternary more elegant for basic if else
	std::cout << ((stuMap.empty()) ? 
		"......No students to display......\n..................................\n" :
		".......Displaying Students........\n");


	for (const auto& [id, Student] : stuMap) {
		Student.displayInfo();
		//std::cout << "..................................\n";
	}
	std::cout << "...............end................\n";
	std::cout << "..................................\n";
}

void StudentManagement::getStudent(int stuID) {
	
	auto it = studentMap.find(stuID);

	if (it != studentMap.end()) {
		std::cout << "\n----------Student found.----------\n";
		it->second.displayInfo();
		std::cout << "\n--------------end-----------------\n";
	}
	else {
		std::cout << "Student with ID: "<< stuID << " not found.\n";
	}

}


	


	