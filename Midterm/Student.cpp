#include <iostream>
#include "Student.h"

using namespace std;

Student::Student() {
	studentID = 0;
	studentName = "";
	grades[0] = 0;
	grades[1] = 0;
	grades[2] = 0;
}

Student::Student(int id, string name, double g1, double g2, double g3) {

	studentID = id;
	studentName = name;

	grades[0] = g1;
	grades[1] = g2;
	grades[2] = g3;
}

int Student::getStudentID() const {
	return studentID;
}

string Student::getStudentName() const {
	return studentName;
}

double Student::getGrade(int index) const {

	if (index >= 0 && index < 3) {
		return grades[index];
	}

	return 0;
}

double Student::getAverage() const {

	double total = 0;

	for (int i = 0; i < 3; i++) {
		total += grades[i];
	}

	return total / 3.0;
}

void Student::displayStudent() const {

	cout << "\nStudent ID: " << studentID;
	cout << "\nStudent Name: " << studentName;

	cout << "\nGrade 1: " << grades[0];
	cout << "\nGrade 2: " << grades[1];
	cout << "\nGrade 3: " << grades[2];

	cout << "\nAverage Grade: " << getAverage() << "%";

	cout << "\n-----------------------------------\n";
}