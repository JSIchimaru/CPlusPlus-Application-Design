#pragma once
#ifndef GRADEMANAGER_H
#define GRADEMANAGER_H

#include "Student.h"

class GradeManager {
private: 
	Student* students;
	int studentCount;
	int capacity;

	void expandCapacity();

	void sortStudents();

public:
	GradeManager();
	~GradeManager();

	GradeManager(const GradeManager&) = delete;
	GradeManager& operator=(const GradeManager&) = delete;

	void addStudent(const Student& student);
	void displayStudents() const;

	int binarySearch(int id) const;

	void searchStudent(int id) const;

	void saveToFile() const;
	void loadFromFile();
};

#endif