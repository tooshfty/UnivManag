#include "Student.h"
#include "StudentManagement.h"
#include <vector>
#include <algorithm>
#include <list>
#include <iostream>
#include <map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>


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


//i could see some benefit to making functions like this more generic to change text based on what we need to display
void StudentManagement::displayStudents(const std::map<int, Student>& stuMap, const CourseManagement& courseMan) {

	std::cout << "..................................\n";
	// ternary more elegant for basic if else
	std::cout << ((stuMap.empty()) ? 
		"......No students to display......\n..................................\n" :
		".......Displaying Students........\n");


	for (const auto& [id, Student] : stuMap) {
		Student.displayInfo(courseMan);
		//std::cout << "..................................\n";
	}
	std::cout << "...............end................\n";
	std::cout << "..................................\n";
}

void StudentManagement::getStudent(int stuID, const CourseManagement& courseMan) {
	
	auto it = studentMap.find(stuID);

	if (it != studentMap.end()) {
		std::cout << "\n----------Student found.----------\n";
		it->second.displayInfo(courseMan);
		std::cout << "\n--------------end-----------------\n";
	}
	else {
		std::cout << "Student with ID: "<< stuID << " not found.\n";
	}

}

void StudentManagement::loadStudentsFromFile(const std::string& filename) {

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "Unable to open " << filename << std::endl;
        return;
    }

    std::string line;

    // Skip the CSV header
    std::getline(file, line);

    int loadedStudents = 0;

    // Read each student row
    while (std::getline(file, line)) {

        std::stringstream ss(line);

        std::string idString;
        std::string name;
        std::string yearString;

        if (!std::getline(ss, idString, ',') ||
            !std::getline(ss, name, ',') ||
            !std::getline(ss, yearString)) {
            continue;
        }

        // Remove carriage return if present
        if (!yearString.empty() && yearString.back() == '\r') {
            yearString.pop_back();
        }

        int id;

        try {
            std::size_t pos;
            id = std::stoi(idString, &pos);

            if (pos != idString.size() || id <= 0) {
                continue;
            }
        }
        catch (const std::exception&) {
            continue;
        }

        Student::StudentYear year;

        // Convert the year string into the StudentYear enum
        if (yearString == "Freshman") {
            year = Student::Freshman;
        }
        else if (yearString == "Sophomore") {
            year = Student::Sophomore;
        }
        else if (yearString == "Junior") {
            year = Student::Junior;
        }
        else if (yearString == "Senior") {
            year = Student::Senior;
        }
        else {
            continue;
        }

        // Construct a student and insert it into the map
        Student newStudent(id, name, year);

        if (studentMap.emplace(id, newStudent).second) {
            ++loadedStudents;
        }

        // Prevent future student IDs from duplicating existing IDs
        if (id >= counter) {
            counter = id + 1;
        }
    }

    file.close();

    std::cout << loadedStudents
              << " students loaded successfully." << std::endl;
}

	
Student* StudentManagement::findStudent(int stuID) {

	auto it = studentMap.find(stuID);
	if (it != studentMap.end()) {
		return &(it->second);
	}
	return nullptr;
}


void StudentManagement::renameStudent(int id, const std::string& name) {
    Student* student = findStudent(id);
    if (student == nullptr) {
        std::cout << "Student not found.\n";
        return;
    }

    student->setName(name);
    std::cout << "Student updated.\n";
}

void StudentManagement::removeStudent(int id) {
    auto student = studentMap.find(id);
    if (student == studentMap.end()) {
        std::cout << "Student not found.\n";
        return;
    }

    if (student->second.hasCourses()) {
        std::cout << "Drop the student's courses and waitlist entries first.\n";
        return;
    }

    studentMap.erase(student);
    std::cout << "Student removed.\n";
}


void StudentManagement::saveStudentsToFile(const std::string& filename) const {
    for (const auto& [id, student] : studentMap) {
        if (student.getName().find(',') != std::string::npos) {
            std::cout << "Rename student " << id << " without commas before saving.\n";
            return;
        }
    }

    std::string tempName = filename + ".tmp";
    std::ofstream file(tempName);
    file << "id,name,year\n";

    for (const auto& [id, student] : studentMap) {
        file << id << ',' << student.getName() << ','
            << student.yearToString(student.getYear()) << '\n';
    }

    file.close();
    if (!file) {
        std::cout << "Unable to write the student CSV.\n";
        return;
    }

    std::error_code error;
    std::filesystem::rename(tempName, filename, error);
    if (error) {
        std::cout << "Unable to replace the student CSV: " << error.message() << '\n';
        return;
    }

    std::cout << "Students saved to " << filename << '\n';
}