#include "Interface.h"
#include "Student.h"
#include "StudentManagement.h"
#include <iostream>
#include <sstream>
#include <string>



Interface::Interface() {
	// Constructor implementation (if needed)
	
}	


void Interface::runMenu() {


	// initialize admin 
	// i wasnt able to get it to work so i named it jesus and now it works 
	StudentManagement jesus(1,"Jesus","Password");
	bool run = true;

	//greeting 
	std::cout << "Welcome.\n";
	displayHints();
	int inputCounter = 0;


	//currently spazzing out if i enter a string for options
	//also not currently handling space separated strings
	while (run) {

		std::cout << "\nPlease select an option: ";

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
			buildStudent(jesus);
		}
		else if (input == 2) {
			//i COULD simplify but id rather setup so admins only responsible
			// for one group of students(freshman, sophomore,etc) 
			// so later on we will setup a login system, function calls will be made by specification
			jesus.displayStudents(jesus.getStudentMap());
		}
		else if (input == 3) {
			displayHints();
		}
		else if (input == 4) {

			findStudent(jesus);

		}
		else
		{
			std::cout << "Please enter valid option";
		}

		++inputCounter;


		//dynamic hint

		if (inputCounter == 10) {
			displayHints();
			inputCounter = 0;
		}



	}


}

void Interface::displayHints() const {

	std::cout << "\n[Commands]\n";
	std::cout << "(Enter '-3' to quit)\n";
	std::cout << "(Enter '1' to add)\n";
	std::cout << "(Enter '2' to display students)\n";
	std::cout << "(Enter '3' for hints)\n";
	std::cout << "(Enter '4' to find student by ID)\n"; //maybe create a better switch menu with more dynamic ability
	//find student, "what would you like to do with student 'john'" or something like that
}



void Interface::addStudentManagement() {


	std::cout << "Please enter your name: ";
	std::string name;
	if (!std::getline(std::cin, name)) {
		
	}
	if (name.find_first_not_of(" \t\r") == std::string::npos) {
		std::cout << "Please enter a name.\n";
		
	}
	std::cout << "Please enter your password: ";
	std::string pass;
	if (!std::getline(std::cin, pass)) {

	}
	if (pass.find_first_not_of(" \t\r") == std::string::npos) {
		std::cout << "Please enter a password.\n";

	}
	StudentManagement newStuMan(stuManCounter, name, pass);
	CourseManagement newCourseMan(stuManCounter, name, pass);
	stuManMap.emplace(stuManCounter, newStuMan);
	courseManMap.emplace(stuManCounter, newCourseMan);
	std::cout << name << " has been added as a student manager.\n";

	++stuManCounter;
}

void Interface::addCourseManagement() {

	
	

}


void Interface::buildStudent( StudentManagement stuMan) {

	std::cout << "Please enter the full-name of student to add: ";
	std::string name;
	if (!std::getline(std::cin, name)) {
		
	}
	if (name.find_first_not_of(" \t\r") == std::string::npos) {
		std::cout << "Please enter a name.\n";
	
	}
	// what goin on
	stuMan.addStudent(name, Student::StudentYear::Junior);


}

void Interface::findStudent(StudentManagement stuMan) {

	std::cout << "Enter the student ID: ";
	std::string idLine;
	if (!std::getline(std::cin, idLine)) {
		
	}

	std::istringstream idInput(idLine);
	int desiredID;
	char extra;
	if (!(idInput >> desiredID) || (idInput >> extra) || desiredID <= 0) {
		std::cout << "Please enter a valid student ID.\n";
		
	}
	//what goin on
	stuMan.getStudent(desiredID);
}

void Interface::initialize(int stuManID) {




	// Initialize student management and course management objects
	// You can add any necessary initialization logic here
}