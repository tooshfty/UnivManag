#ifndef COURSEMANAGEMENT_H
#define COURSEMANAGEMENT_H

#include "Course.h"
#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <string>
#include <map>
#include <deque>

class StudentManagement;

class CourseManagement {
public:
    CourseManagement(int ID, std::string courseManName, std::string password);

    // course records
    void addCourse(const std::string& courseTitle, const std::string& instructor,
                   int maxStudents, int waitListCap);
    void updateCourse(int courseID, const std::string& title,
                      const std::string& instructor);
    void removeCourse(int courseID);

    // lookup and display
    int getCourseIDCounter() const;
    const std::map<int, Course>& getCourseMap() const;
    void getCourse(int courseID, const StudentManagement& students);
    void displayCourses(const std::map<int, Course>& courseMap) const;

    // enrollment operations
    void enrollStudent(StudentManagement& stuManager, int studentID, int courseCode);
    void dropStudent(StudentManagement& stuManager, int studentID, int courseCode);

    // csv files
    void loadCoursesFromFile(const std::string& filename);
    void saveCoursesToFile(const std::string& filename) const;

    // course records keyed by code
    std::map<int, Course> courseMap;

private:
    // logging helper
    void logEnrollment(int studentID, int courseCode, const std::string& action);

    // manager details
    std::string courseManName;
    int courseManID;
    std::string courseManPassword;

    // next course code and enrollment history
    int courseIDCounter = 1001;
    std::deque<std::string> activityLog;
};

#endif
