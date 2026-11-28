#include "Student.h"
#include "StudentManagement.h"
#include <iostream>
#include <list>
#include <sstream>
#include <string>

int main() {
	
	// initialize admin 
	StudentManagement jesus(StudentManagement::Junior);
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
		std::string line;
		if (!std::getline(std::cin, line)) {
			break;
		}

		std::istringstream choice(line);
		char extra;
		if (!(choice >> input) || (choice >> extra)) {
			std::cout << "Please enter a valid option.\n";
			continue;
		}

		if (input == -3) {
			run = false;
			std::cout << "Exiting.";
		}
		else if (input == 1) {
			std::cout << "Please enter the full-name of student to add: ";
			std::string name;
			if (!std::getline(std::cin, name)) {
				break;
			}
			if (name.find_first_not_of(" \t\r") == std::string::npos) {
				std::cout << "Please enter a name.\n";
				continue;
			}
			jesus.addStudent(name);
		}
		else if (input == 2) {
			//i COULD simplify but id rather setup so admins only responsible
			// for one group of students(freshman, sophomore,etc) 
			// so later on we will setup a login system, function calls will be made by specification
			jesus.displayStudents(jesus.getStudentMap());
		}
		else if (input == 3) {
			jesus.displayHints();
		}
		else if (input == 4) {

			int desiredID;
			std::string idLine;
			if (!std::getline(std::cin, idLine)) {
				break;
			}

			jesus.getStudent(desiredID);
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