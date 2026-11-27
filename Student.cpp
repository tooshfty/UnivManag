#include "Student.h"
#include <iostream>
#include <random>


Student::Student(const std::string& n, const std::list<std::string>& c) {
    fullName = n;
    studentID = genID();
    courses = c;
}

int Student::genID() {

    std::random_device rd;

    // 2. Seed the Mersenne Twister engine
    std::mt19937 gen(rd());

    // 3. Define the range (inclusive)
    std::uniform_int_distribution<int> dist(1, 2000);

    // 4. Generate numbers
   
    int newID = dist(gen);
	bool isUnique = false;

    // probably replace with for each
	for (int i = 0; i < stuIDS.size(); ++i) {
		if (stuIDS[i] == newID) {
			isUnique = false;
			break; // Exit the loop if a duplicate is found, we already know it's not unique
		}
	}

    if (isUnique) {
		stuIDS.push_back(newID);
		return newID;
	}
	else {
		// If not unique, recursively call genID() to generate a new ID
		return genID();

    }
    
    return 0;
}