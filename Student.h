#ifndef STUDENT_H
#define STUDENT_H
#include <vector>
#include <algorithm>
#include <list>
#include <algorithm>
#include <string>



class CourseManagement;//courseMan always gets the job done

// Student class definition
class Student {

public:
    
    enum StudentYear {
        Freshman,   // 0
        Sophomore, // 1
        Junior,   // 2
        Senior   // 3
    };


    //Unneccesary for construction but useful for other operations
    enum class AcademicStanding {
        HonorRoll,       // 0
        Unrestricted,   // 1
        Probation,     // 2
        Suspended,    // 3
        NotEvaluated // 4
    };

    //Student constructor
    Student(int idNum, const std::string& name, StudentYear StuYear);

    //Student printing helper
    void displayInfo(const CourseManagement& courseMan) const;

    //Student printing helper
    void displayCourses(const CourseManagement& courseMan) const;
    void displayWaitlist(const CourseManagement& courseMan) const;
    //gpa getter
    double getGPA() const;

    //academic standing getter/helper
    AcademicStanding getAcademicStanding();


    void addCourse(int courseCode);
    void dropCourse(int courseCode, int dropResult);
	void waitlistCourse(int courseCode);
 


    //Student status helperz
    bool canReg(AcademicStanding);

    std::string standingToString(AcademicStanding standing) const;

    std::string yearToString(StudentYear yr) const;


    const std::string& getName() const { return fullName; }
    void setName(const std::string& name) { fullName = name; }
    StudentYear getYear() const { return year; }

    bool hasCourses() const {
        return !courses.empty() || !waitlistCourses.empty();
    }




    //constants variables
    static constexpr int MAXTARDY = 15;
    static constexpr int MAXABSENT = 10;
    static constexpr double MINGPA = 1.5;
    static constexpr double MAXGPA = 4;
    static constexpr int MINCOURSES = 3;
    static constexpr int MAXCOURSES = 5;


private:

    //essentials for construction
    std::string fullName;
    int studentID;
	//list of courses student is enrolled in, list of courses student is waitlisted for
    //might need int instead of string, but prolly need a helper for displaying course inf 
    std::list<int> courses;
    std::list<int> waitlistCourses;
    StudentYear year;


    //additional variables/trackers
    double gpa = -1.0;
    int numTardy = 0;
    int numAbsent = 0;
    AcademicStanding stuStanding;

};

#endif 