#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "GradeManager.h"

using namespace std;

GradeManager::GradeManager() {
	capacity = 5;
	studentCount = 0;

	students = new Student[capacity];
}

GradeManager::~GradeManager() {
	delete[] students;
}

void GradeManager::expandCapacity() {

	capacity *= 2;

	Student* newStudents = new Student[capacity];

	for (int i = 0; i < studentCount; i++) {
		newStudents[i] = students[i];
	}

	delete[] students;

	students = newStudents;
}

void GradeManager::sortStudents() {

	for (int i = 0; i < studentCount - 1; i++) {

		for (int j = 0; j < studentCount - i - 1; j++) {

			if (students[j].getStudentID() >
				students[j + 1].getStudentID()) {

				swap(students[j], students[j + 1]);
			}
		}
	}
}

void GradeManager::addStudent(const Student& student) {

	if (binarySearch(student.getStudentID()) != -1) {
		cout << "A student with that ID already exists.\n";
		return;
	}

	if (studentCount == capacity) {
		expandCapacity();
	}

	students[studentCount] = student;
	studentCount++;

	sortStudents();

	cout << "\nStudent successfully added.\n";
}

void GradeManager::displayStudents() const {

	if (studentCount == 0) {
		cout << "\nNo student records found.\n";
		return;
	}

	cout << "\n========== STUDENT RECORDS ==========\n";

	for (int i = 0; i < studentCount; i++) {
		students[i].displayStudent();
	}
}

int GradeManager::binarySearch(int id) const {

	int left = 0;
	int right = studentCount - 1;

	while (left <= right) {

		int middle = left + (right - left) / 2;

		if (students[middle].getStudentID() == id) {
			return middle;
		}

		if (students[middle].getStudentID() < id) {
			left = middle + 1;
		}
		else {
			right = middle - 1;
		}
	}

	return -1;
}

void GradeManager::searchStudent(int id) const {

	int index = binarySearch(id);

	if (index != -1) {
		cout << "\nStudent found.\n";
		students[index].displayStudent();
	}
	else {
		cout << "\nStudent ID not found.\n";
	}
}

void GradeManager::saveToFile() const {

	ofstream file("students.txt");

	if (!file.is_open()) {
		cout << "\nError: Could not save student records.\n";
		return;
	}

	for (int i = 0; i < studentCount; i++) {

		file << students[i].getStudentID() << "|"
			<< students[i].getStudentName() << "|"
			<< students[i].getGrade(0) << "|"
			<< students[i].getGrade(1) << "|"
			<< students[i].getGrade(2) << "\n";
	}

	file.close();

	cout << "\nStudent records saved successfully.\n";
}

void GradeManager::loadFromFile() {

	ifstream file("students.txt");

	if (!file.is_open()) {
		cout << "\nNo existing student file found. Starting fresh.\n";
		return;
	}

	string line;

	while (getline(file, line)) {

		stringstream ss(line);

		int id;
		string name;
		double grade1, grade2, grade3;

		string idText, grade1Text, grade2Text, grade3Text;

		if (!getline(ss, idText, '|') ||
			!getline(ss, name, '|') ||
			!getline(ss, grade1Text, '|') ||
			!getline(ss, grade2Text, '|') ||
			!getline(ss, grade3Text, '|')) {
			continue;
		}

		try {
			size_t pos;

			id = stoi(idText, &pos);
			if (pos != idText.size()) continue;

			grade1 = stod(grade1Text, &pos);
			if (pos != grade1Text.size()) continue;

			grade2 = stod(grade2Text, &pos);
			if (pos != grade2Text.size()) continue;

			grade3 = stod(grade3Text, &pos);
			if (pos != grade3Text.size()) continue;

			if (id <= 0 ||
				grade1 < 0 || grade1 > 100 ||
				grade2 < 0 || grade2 > 100 ||
				grade3 < 0 || grade3 > 100) {
				continue;
			}

			addStudent(Student(id, name, grade1, grade2, grade3));
		}
		catch (...) {
			continue;
		}
	}

	file.close();

	cout << "\nStudent records loaded successfully.\n";
}