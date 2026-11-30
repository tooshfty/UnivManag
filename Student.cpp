#include "Student.h"
#include "CourseManagement.h"
#include <iostream>
#include <random>

Student::Student(int idNum, const std::string& name,StudentYear stuYear) {
    fullName = name;
    studentID = idNum;
    courses = std::list <int>();
	waitlistCourses = std::list<int>();
    year = stuYear;
    stuStanding = getAcademicStanding();
}

// academic accessors and checks
double Student::getGPA()const {
    //Nice to have, not need
    return gpa;
}

Student::AcademicStanding Student::getAcademicStanding() {

    if (gpa < 0.0) {
        return AcademicStanding::NotEvaluated;
    }

    //Check for Suspension first (exceeded max absences/tardies or failing GPA)
    if (numAbsent >= MAXABSENT || numTardy >= MAXTARDY || gpa < 1.5) {
        return AcademicStanding::Suspended;
    }
    //Check for Honor Roll (high GPA and minimal absences)
    else if (gpa >= 3.5 && numAbsent <= MAXTARDY) {
        return AcademicStanding::HonorRoll;
    }
    //Check for Unrestricted (passing GPA and within attendance limits)
    else if (gpa >= 2.0) {
        return AcademicStanding::Unrestricted;
    }
    //Fallback for GPA between 1.5 and 1.99
    else {
        return AcademicStanding::Probation;
    }
}

bool Student::canReg(AcademicStanding) {
    //Nice to have, not need
    return false;
}

// enrolled and waitlisted courses
void Student::addCourse(int courseCode) {

	courses.push_back((courseCode));

}

void Student::waitlistCourse(int courseCode) {

    waitlistCourses.push_back(courseCode);

}

void Student::dropCourse(int courseCode, int dropResult) {

    if (dropResult == 2) {
        std::string courseStr = std::to_string(courseCode);
        auto it = std::find(courses.begin(), courses.end(), courseCode);
        if (it != courses.end()) {
            courses.erase(it);
        }
    }
    else if (dropResult == 3) {
        auto it = std::find(waitlistCourses.begin(), waitlistCourses.end(), courseCode);
        if (it != waitlistCourses.end()) {
            waitlistCourses.erase(it);
        }

    }

}

// display and text helpers
void Student::displayInfo(const CourseManagement& courseMan) const {
    std::cout << "..................................\n";
    std::cout << "Name: " << fullName << std::endl;
    std::cout << "ID: " << studentID << std::endl;
    std::cout << "Year: " << yearToString(year) << std::endl;
    std::cout << "Academic Standing: "<< standingToString(stuStanding) << std::endl;
    std::cout << "GPA: " << getGPA() << std::endl;
    std::cout << "Enrolled courses: ";
    displayCourses(courseMan);
    std::cout << "Waitlisted courses: ";
    displayWaitlist(courseMan);
    std::cout << "\n..................................\n";

}

void Student::displayCourses(const CourseManagement& courseMan) const {

    for (const auto& code : courses) {
        auto it = courseMan.courseMap.find(code);

        if (it != courseMan.courseMap.end()) {
            std::cout << it->first << " - " << it->second.courseTitle << '\n';
        }
        else {
            std::cout << code << " - Course unavailable\n";
        }
    }
}

void Student::displayWaitlist(const CourseManagement& courseMan) const {

    for (const auto& code : waitlistCourses) {
        auto it = courseMan.courseMap.find(code);

        if (it != courseMan.courseMap.end()) {
            std::cout << it->first << " - " << it->second.courseTitle << '\n';
        }
        else {
            std::cout << code << " - Course unavailable\n";
        }
    }
}

std::string Student::standingToString(AcademicStanding standing) const {
    switch (standing) {
    case AcademicStanding::HonorRoll:    return "Honor Roll";
    case AcademicStanding::Unrestricted: return "Unrestricted";
    case AcademicStanding::Probation:    return "Probation";
    case AcademicStanding::Suspended:    return "Suspended";
    case AcademicStanding::NotEvaluated: return "Not evaluated";
    default:                             return "Unknown";
    }
}

std::string Student::yearToString(StudentYear yr) const {
    switch (yr) {
    case Freshman:  return "Freshman";
    case Sophomore: return "Sophomore";
    case Junior:    return "Junior";
    case Senior:    return "Senior";
    default:        return "Unknown";
    }
}
