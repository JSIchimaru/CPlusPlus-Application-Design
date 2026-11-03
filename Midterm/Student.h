#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
using namespace std;

class Student {
private:
	int studentID;
	string studentName;
	double grades[3];

public:
	Student();

	Student(int id, string name, double g1, double g2, double g3);

	int getStudentID() const;
	string getStudentName() const;
	double getAverage() const;
	double getGrade(int index) const;

	void displayStudent() const;
};

#endif