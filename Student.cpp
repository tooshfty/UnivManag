#include "Student.h"
#include <iostream>
#include <random>


Student::Student(int idNum, const std::string& name,StudentYear stuYear) {
    fullName = name;
    studentID = idNum;
    courses = std::list <std::string>();
    year = stuYear;
    stuStanding = getAcademicStanding();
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


//deal with later, maybe in another class
bool Student::canReg(AcademicStanding) {
    //Nice to have, not need
    return false;
}


double Student::getGPA()const {
    //Nice to have, not need
    return gpa;
}

void Student::displayInfo() const {
    std::cout << "..................................\n";
    std::cout << "Name: " << fullName << std::endl;
    std::cout << "ID: " << studentID << std::endl;
    std::cout << "Year: " << yearToString(year) << std::endl;
    std::cout << "Academic Standing: "<< standingToString(stuStanding) << std::endl;
    std::cout << "GPA: " << getGPA() << std::endl;
    displayCourses();
    std::cout << "..................................\n";
    
}


void Student::displayCourses() const{
    for (const auto& course : courses) {
        std::cout << course << " ";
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