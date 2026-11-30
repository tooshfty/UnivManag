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
	CourseManagement jezuz(1, "Jezuz", "Password");
	jesus.loadStudentsFromFile("students.csv");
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

		switch (input) {
		
		case 1:
			buildStudent(jesus);
			break;
		case 2:
			findStudent(jesus,jezuz);
			break;
		case 3:
			registerStudent(jesus, jezuz);
			break;
		case 4:
			dropStudent(jesus, jezuz);
			break;
		case 5:
			jesus.displayStudents(jesus.getStudentMap(),jezuz);
			break;
		case 6:
			buildCourse(jezuz);
			break;
		case 7:
			jezuz.displayCourses(jezuz.getCourseMap());
			break;
		case 8:
			findCourse(jezuz);
			break;
		case 9:
			addStudentManagement();
			break;
		case 10:
			
			displayHints();
			break;
		case -3:
			run = false;
			std::cout << "Exiting.";
			break;

		}
		++inputCounter;


		//dynamic hint

		if (inputCounter == 6) {
			displayHints();
			inputCounter = 0;
		}



	}


}

void Interface::displayHints() const {

	std::cout << "\n[Commands]\n";
	std::cout << "(Enter '1' to add a new student)\n";
	std::cout << "(Enter '2' to find student by ID)\n"; //maybe create a better switch menu with more dynamic ability
	//find student, "what would you like to do with student 'john'" or something like that
	std::cout << "(Enter '3' to register students for courses)\n";
	std::cout << "(Enter '4' to drop students from courses)\n";
	std::cout << "(Enter '5' to display students)\n";
	std::cout << "(Enter '6' to create a course)\n";
	std::cout << "(Enter '7' to display courses)\n";
	std::cout << "(Enter '8' to find course by ID)\n";
	std::cout << "(Enter '9' to add student manager)\n";
	std::cout << "(Enter '10' for hints)\n";
	std::cout << "(Enter '0' to quit)\n";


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
	std::cout << name << " has been added as a student and course manager.\n";

	++stuManCounter;
}


void Interface::buildStudent(StudentManagement& stuMan) {

	std::cout << "Please enter the full-name of student to add: ";
	std::string name;
	if (!std::getline(std::cin, name)) {
		
	}
	if (name.find_first_not_of(" \t\r") == std::string::npos) {
		std::cout << "Please enter a name.\n";
		return;
	}
	
	stuMan.addStudent(name, Student::StudentYear::Junior);

}


// most of the block is just handling input, follows the same logic just bulky
void Interface::buildCourse(CourseManagement& courseMan) {
	std::string courseTitle = promptText("Enter the course title: ");
	if (courseTitle.empty()) return;

	std::string instructor = promptText("Enter the instructor's full name: ");
	if (instructor.empty()) return;

	int rosterSize = promptNum("Enter the course capacity: ");
	if (rosterSize == -1) return;

	int waitlistCap = promptNum("Enter the waitlist capacity: ", 0);
	if (waitlistCap == -1) return;

	courseMan.addCourse(courseTitle, instructor, rosterSize, waitlistCap);
}

void Interface::findStudent(StudentManagement& stuMan, CourseManagement& courseMan) {

	std::cout << "Enter the student ID: ";
	std::string idLine;
	if (!std::getline(std::cin, idLine)) {
		
	}

	std::istringstream idInput(idLine);
	int desiredID;
	char extra;
	if (!(idInput >> desiredID) || (idInput >> extra) || desiredID <= 0) {
		std::cout << "Please enter a valid student ID.\n";
		return;
	}
	
	stuMan.getStudent(desiredID, courseMan);
}

void Interface::findCourse(CourseManagement& courseMan) {

	std::cout << "Enter the student ID: ";
	std::string idLine;
	if (!std::getline(std::cin, idLine)) {

	}

	std::istringstream idInput(idLine);
	int desiredID;
	char extra;
	if (!(idInput >> desiredID) || (idInput >> extra) || desiredID <= 0) {
		std::cout << "Please enter a valid student ID.\n";
		return;
	}

	courseMan.getCourse(desiredID);
}

void Interface::initialize(int stuManID) {




	// Initialize student management and course management objects
	// You can add any necessary initialization logic here
}


void Interface::registerStudent(StudentManagement& stuMan,CourseManagement& courseMan) {

	int stuID = promptNum("Enter the student ID: ");
	if (stuID == -1) return;

	int courseID = promptNum("Enter the course ID: ");
	if (courseID == -1) return;

	courseMan.enrollStudent(stuMan, stuID, courseID);

}

void Interface::dropStudent(StudentManagement& stuMan, CourseManagement& courseMan) {
	
	int stuID = promptNum("Enter the student ID: ");
	if (stuID == -1) return;

	int courseID = promptNum("Enter the course ID: ");
	if (courseID == -1) return;

	courseMan.dropStudent(stuMan, stuID, courseID);
}


void Interface::removeCourse(StudentManagement& stuMan, CourseManagement& courseMan) {

	int courseID = promptNum("Enter the course ID: ");
	if (courseID == -1) return;
	courseMan.removeCourse(courseID);
}

//helper method because we ended up writing the same prompts over and over
std::string Interface::promptText(const std::string& message) {
	std::cout << message;

	std::string text;
	if (!std::getline(std::cin, text)) {
		return {};
	}

	if (text.find_first_not_of(" \t\r") == std::string::npos) {
		std::cout << "Please enter a value.\n";
		return {};
	}

	return text;
}

//helper method because we ended up writing the same prompts over and over
int Interface::promptNum(const std::string& message, int minimum) {
	std::cout << message;

	std::string line;
	if (!std::getline(std::cin, line)) {
		return -1;
	}

	std::istringstream input(line);
	int number;
	char extra;
	if (!(input >> number) || (input >> extra) || number < minimum) {
		std::cout << "Enter a whole number of at least " << minimum << ".\n";
		return -1;
	}
	return number;
}