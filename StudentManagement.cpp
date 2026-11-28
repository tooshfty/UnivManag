#include "Student.h"
#include "StudentManagement.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <iostream>
#include <map>


// default constructor
StudentManagement::StudentManagement(StudentGroup group)
	: stuGroup(group), counter(1001) {
	determineCounter(group);
}


//admininistrators deal with students assigned to them by their school year.
//counter will reflect studentID
void StudentManagement::determineCounter(StudentGroup stuGroup){
	
	switch (stuGroup) {
	case Freshman:
		counter = 10001;
		break;
	case Sophomore:
		counter = 20002;
		break;
	case Junior:
		counter = 30003;
		break;
	case Senior:
		counter = 40004;
		break;
	case Master:
		counter = 10001;
		break;
	default:
		break;
	}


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


	void StudentManagement::displayHints() {

		std::cout << "\n[Commands]\n";
		std::cout << "(Enter '-3' to quit)\n";
		std::cout << "(Enter '1' to add)\n";
		std::cout << "(Enter '2' to display students)\n";
		std::cout << "(Enter '3' for hints)\n";
		std::cout << "(Enter '4' to find student by ID)\n"; //maybe create a better switch menu with more dynamic ability
		//find student, "what would you like to do with student 'john'" or something like that
}


	