// MidwayProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <limits>
#include "GradeManager.h"

using namespace std;

int main() {
    
    // =================================
    // Application Information
    // =================================

    string applicationName = "Student Grade Tracker";
    double versionNumber = 1.0;

    // =================================
    // Display Information
    // =================================

    cout << "===================================\n";
    cout << "Welcome to " << applicationName << "\n";
    cout << "Version: " << versionNumber << "\n";
    cout << "===================================\n";

    cout << "Integer: " << sizeof(int) << " bytes\n";
    cout << "Double: " << sizeof(double) << " bytes\n";
    cout << "Character: " << sizeof(char) << " bytes\n";
    cout << "Boolean: " << sizeof(bool) << " bytes\n";
    cout << "String object: " << sizeof(string) << " bytes\n";

    // =================================
    // Create Grade Manager
    // =================================

    GradeManager manager;

    manager.loadFromFile();

    // =================================
    // Main Menu
    // =================================

    int choice = 0;

    do {

        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search for Student\n";
        cout << "4. Save Student Records\n";
        cout << "5. Exit\n";
        cout << "===============================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {

            cout << "\nInvalid input. Please enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        // =================================
        // Menu Selection
        // =================================

        switch (choice) {

        case 1: {

            int id;
            string name;
            double grade1, grade2, grade3;

            cout << "\nEnter Student ID: ";
            
            if (!(cin >> id) || id <= 0) {
                cout << "Invalid student ID.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Student Name: ";
            getline(cin, name);

            if (name.empty() || name.find('|') != string::npos) {
                cout << "Invalid student name.\n";
                break;
            }

            cout << "Enter Grade 1: ";

            if (!(cin >> grade1) || grade1 < 0 || grade1 > 100) {
                cout << "Invalid grade. enter a value from 0 to 100.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            cout << "Enter Grade 2: ";

            if (!(cin >> grade2) || grade2 < 0 || grade2 > 100) {
                cout << "Invalid grade. enter a value from 0 to 100.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            cout << "Enter Grade 3: ";

            if (!(cin >> grade3) || grade3 < 0 || grade3 > 100) {
                cout << "Invalid grade. enter a value from 0 to 100.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            Student newStudent(id, name, grade1, grade2, grade3);

            manager.addStudent(newStudent);

            break;
        }

        case 2:
            
            manager.displayStudents();

            break;

        case 3: {

            int searchID;

            cout << "\nEnter Student ID to search: ";

            if (!(cin >> searchID)) {
                cout << "Invalid input.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }

            manager.searchStudent(searchID);

            break;
        }

        case 4:

            manager.saveToFile();

            break;

        case 5:

            manager.saveToFile();

            cout << "\nThank you for using Student Grade Tracker.\n";

            break;

        default:

            cout << "\nInvalid menu selection. Try again.\n";

            break;
        }

    } while (choice != 5);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
