#ifndef STUDENT_H
#define STUDENT_H

#include <vector>
#include <algorithm>
#include <list>
#include <string>

class CourseManagement;

class Student {
public:
    // student year and academic standing
    enum StudentYear {
        Freshman,
        Sophomore,
        Junior,
        Senior
    };

    enum class AcademicStanding {
        HonorRoll,
        Unrestricted,
        Probation,
        Suspended,
        NotEvaluated
    };

    Student(int idNum, const std::string& name, StudentYear StuYear);

    // getters and setters
    const std::string& getName() const { return fullName; }
    void setName(const std::string& name) { fullName = name; }
    StudentYear getYear() const { return year; }
    double getGPA() const;
    AcademicStanding getAcademicStanding();
    bool canReg(AcademicStanding);

    // enrolled and waitlisted courses
    bool hasCourses() const {
        return !courses.empty() || !waitlistCourses.empty();
    }
    void addCourse(int courseCode);
    void waitlistCourse(int courseCode);
    void dropCourse(int courseCode, int dropResult);

    // display and text helpers
    void displayInfo(const CourseManagement& courseMan) const;
    void displayCourses(const CourseManagement& courseMan) const;
    void displayWaitlist(const CourseManagement& courseMan) const;
    std::string standingToString(AcademicStanding standing) const;
    std::string yearToString(StudentYear yr) const;

    // academic limits
    static constexpr int MAXTARDY = 15;
    static constexpr int MAXABSENT = 10;
    static constexpr double MINGPA = 1.5;
    static constexpr double MAXGPA = 4;
    static constexpr int MINCOURSES = 3;
    static constexpr int MAXCOURSES = 5;

private:
    // student details and course lists
    std::string fullName;
    int studentID;
    std::list<int> courses;
    std::list<int> waitlistCourses;
    StudentYear year;

    // academic tracking
    double gpa = -1.0;
    int numTardy = 0;
    int numAbsent = 0;
    AcademicStanding stuStanding;
};

#endif
