#include "Student.h"
#include "StudentManagement.h"
#include <iostream>
#include <list>



int main() {
	
	// initialize admin 
	StudentManagement jesus;
	bool run = true;

	//greeting 
	std::cout << "Welcome.\n";
	jesus.displayHints();
	int inputCounter = 0;

	//currently spazzing out if i enter a string for options
	//also not currently handling space separated strings
	while(run){
		
		std::cout << "Please select an option: ";
		int input;
		std::cin >> input;

		if (input == -3) {
			run = false;
			std::cout << "Exiting.";
		}
		else if (input == 1) {
			std::cout << "Please enter the full-name of student to add: ";
			std::string name;
			std::cin >> name;
			jesus.addStudent(name);
		}
		else if (input == 2) {
			jesus.displayStudents(jesus.getStudentMap());
		}
		else if (input == 3) {
			jesus.displayHints();
		}
		else
		{
			std::cout << "Please enter valid option";
		}
		++inputCounter;


		//dynamic hint
	
		if (inputCounter == 10) {
			jesus.displayHints();
			inputCounter = 0;
		}
		

	
	}

	return 0;
}