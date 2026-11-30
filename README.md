# University Management System

**By Ryan Ferguson and Lorrany Evangelista S M**

## Project Description

This project is a university management system developed in C++. 
It is designed to help manage student and course information using object-oriented programming.

## Features

- Display students
- Search for students by ID
- Manage student academic information
- Store course and instructor information

## Programming Language

- C++

## Project Files

The project contains the following files:

- **Course.cpp / Course.h** - Defines the course class
- **CourseManagement.cpp / CourseManagement.h** - Manages course records, and student enrollment
- **Interface.cpp / Interface.h** - Handles the user input and menu options 
- **Student.cpp / Student.h** - Stores student information
- **StudentManagement.cpp / StudentManagement.h** - Manages student records, and loading student data from the csv file
- **UnivManag.slnx** - Solution file
- **UnivManag.vcxproj** - 
- **courses.csv** - Contains 40 courses, including course codes, course title, instructors name, capacities and waitlist capacities
- **students.csv** - Contains 60 fictional students, including student IDs, full names and what academic years. 

## How to Run the Program
Download or use supplied zip file
Run program, follow prompts

## How to Use the Program
We would recommend inspecting the TESTING_IMAGES file inside the zip to see the basic format of the program
Consider starting with displaying students and courses(there will be dozens of each on the screen), then add/remove/modify then FIND to see how changes have been implemented
Selecting the save options for students and courses will allow the program to load from the updated csv files next time you launch
command menu will automatically display itself after 6 inputs using the menus as a convenience feature.

## Project Goal

The goal is to develop a fuctional system using C++. It helps to manage student records, courses, enrollment, and waitlish

## ROLES AND RESPONSIBILITIES

Ryan: Worked on core logic of interface menu, connecting students and courses with their proper managements.

Lorrany: Worked on file reading/saving to load containers with pre-existing data. Also supplied csv files with sample data, README documentation.

