#include "Course.h"
#include <iterator>


// good enough for now, can add extra features for handling students academic standing etc.
Course::Course(int code, const std::string& title, const std::string& instructor, int cap, int waitListCap)
	: courseCode(code), courseTitle(title), instructorName(instructor), capacity(cap), waitListCap(waitListCap) {
	stuRoster = std::set<int>();
	


}



void Course::displayCourseInfo() const {

	std::cout << "..................................\n";
	std::cout << "Course Code: " << courseCode << std::endl;
	std::cout << "Course Title: " << courseTitle << std::endl;
	std::cout << "Instructor Name: " << instructorName << std::endl;
	std::cout << "Capacity: " << capacity << std::endl;
	std::cout << "Wait List Capacity: " << waitListCap << std::endl;
	std::cout << "..................................\n";
}

//int return over bool because 3 options means we can look for specific values to indicate the status.
//can implement checking for academic standing later
int Course::enrollStudent(int studentID) {
    if (stuRoster.contains(studentID)) {
        std::cout << "Student is already enrolled.\n";
        return 3;
    }

    auto pending = waitList;
    while (!pending.empty()) {
        if (pending.front() == studentID) {
            std::cout << "Student is already on the waitlist.\n";
            return 3;
        }
        pending.pop();
    }

    if (std::ssize(stuRoster) < capacity) {
        stuRoster.insert(studentID);
        std::cout << "Student enrolled.\n";
        return 1;
    }
    if (std::ssize(waitList) < waitListCap) {
        waitList.push(studentID);
        std::cout << "Student added to the waitlist.\n";
        return 2;
    }

    std::cout << "The waitlist is full.\n";
    return 3;
}

int Course::dropStudent(int studentID) {
    if (stuRoster.erase(studentID) != 0) {
        std::cout << "Student dropped from roster.\n";
        return 2;
    }

    bool removed = false;
    for (auto remaining = waitList.size(); remaining > 0; --remaining) {
        int id = waitList.front();
        waitList.pop();
        if (id == studentID) {
            removed = true;
        }
        else {
            waitList.push(id);
        }
    }

    if (removed) {
        std::cout << "Student dropped from waitlist.\n";
        return 3;
    }

    std::cout << "Student is on neither list.\n";
    return 1;
}


