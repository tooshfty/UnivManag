#include "Student.h"
#include "StudentManagement.h"
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <IOstream>
#include <map>


// default constructor
StudentManagement::StudentManagement() {

	// counter starts at 1001, first student will have ID of 1001
	counter = 1001;

	// only one management object will be created, so we can initialize the map here
	studentMap = std::map<int, Student>();

}

void StudentManagement::addStudent(const std::string& name) {

	//temp student to add to map, student id will equal counter so it should be difficult to duplicate
	//might need to create the student somewhere else, this is fine for now i guess.
	Student tempStu(counter, name);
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
	for (const auto& [id, Student] : stuMap) {
		Student.displayInfo();
		std::cout << "\n";
	}
}


	void StudentManagement::displayHints() {

		std::cout << "(Enter '-3' to quit)\n";
		std::cout << "(Enter '1' to add)\n";
		std::cout << "(Enter '2' to display students)\n";
		std::cout << "(Enter '3' for hints)\n";
}
