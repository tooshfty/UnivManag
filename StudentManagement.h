#ifndef StudentManagement_H
#define StudentManagement_H

#include "Student.h"
#include <vector>
#include <algorithm>
#include <list>
#include <iostream>
#include <map>

class CourseManagement;

class StudentManagement {
public:
    StudentManagement(int ID, std::string stuManName, std::string password);

    // student records
    void addStudent(const std::string& name, Student::StudentYear StuYear);
    void renameStudent(int id, const std::string& name);
    void removeStudent(int id);

    // lookup and display
    int getCounter();
    const std::map<int, Student>& getStudentMap() const;
    Student* findStudent(int stuID);
    void getStudent(int stuID, const CourseManagement& courseMan);
    void displayStudents(const std::map<int, Student>& stuMap,
                         const CourseManagement& courseMan);

    // csv files
    void loadStudentsFromFile(const std::string& filename);
    void saveStudentsToFile(const std::string& filename) const;

    // student year and id setup
    Student::StudentYear StuYear;
    void determineCounter();

private:
    // records keyed by student id and the next id
    std::map<int, Student> studentMap;
    int counter = 1001;

    // manager details
    std::string stuManName;
    int stuManID;
    std::string stuManPassword;
};

#endif
