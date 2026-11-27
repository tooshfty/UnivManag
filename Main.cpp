#include "Student.h"
#include <iostream>
#include <list>



int main() {




	// Create a list of courses for the student
	std::list<std::string> courses = { "Math", "Science", "History" };


	Student master("Master Student", courses);


	// Create a Student object
	Student student("John Doe", courses);


	// Display the student's information
	student.displayInfo();






	return 0;
}