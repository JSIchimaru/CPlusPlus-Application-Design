// FirstApplication.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <stdexcept>
#include "RecordTools.h"

using namespace std;


int main() {

    // =================================
    // Application information
    // =================================

    string userName = "Joe";
    string applicationName = "My Book Tracker";
    double versionNumber = 10.0;

    // =================================
    // Dataset
    // =================================

    int bookIDs[MAX_BOOKS] = {};

    string bookTitles[MAX_BOOKS] = {};

    string authors[MAX_BOOKS] = {};

    int publicationYears[MAX_BOOKS] = {};
    
    int bookCount = 0;

    // =================================
    // Load books from CSV file
    // =================================

    fstream MyFile("books.csv", ios::in);

    if (!MyFile.is_open()) {
        cout << "Error: could not open books.csv." << endl;
        cout << "Make sure the file is in the correct directory."
            << endl;
        return 1;
    }

    string header;
    getline(MyFile, header);

    string title;
    string author;
    string yearText;

    while (
        bookCount < MAX_BOOKS &&
        getline(MyFile, title, ',') &&
        getline(MyFile, author, ',') &&
        getline(MyFile, yearText)
        ) {
        try {
            // Validate title and author
            if (title.find_first_not_of(" \t\r\n") == string::npos ||
                author.find_first_not_of(" \t\r\n") == string::npos) {

                cout << "Skipping a row with an empty title or author."
                    << endl;
                continue;
            }

            // Convert year text into an integer
            size_t position;
            int year = stoi(yearText, &position);

            // Make sure the year contains no extra characters
            if (yearText.find_first_not_of(" \t\r\n", position)
                != string::npos) {

                cout << "Skipping a row with an invalid year."
                    << endl;
                continue;
            }

            // Validate publication year
            if (year < MIN_PUBLICATION_YEAR ||
                year > MAX_PUBLICATION_YEAR) {

                cout << "Skipping a row with an unreasonable "
                    << "publication year." << endl;
                continue;
            }

            // Store valid records
            bookIDs[bookCount] = bookCount + 1;
            bookTitles[bookCount] = title;
            authors[bookCount] = author;
            publicationYears[bookCount] = year;

            bookCount++;
        }
        catch (const exception&) {
            cout << "Skipping a row with invalid information."
                << endl;
        }
    }

    MyFile.close();

    cout << "\nLoaded " << bookCount
        << " valid books from books.csv." << endl;

    // =================================
    // Display welcome screen
    //=================================

    cout << "===================================" << endl;
    cout << "       Welcome to My Book Tracker  " << endl;
    cout << "===================================" << endl;
    cout << "User: " << userName << endl;
    cout << "Application: " << applicationName << endl;
    cout << "Version: " << versionNumber << endl;
    cout << "===================================" << endl;

    showMessage();

    // ================================
    // Book class objects
    // ================================
    
    if (bookCount >= 2) {

        Book book1(
            bookTitles[0],
            authors[0],
            bookIDs[0],
            publicationYears[0]
        );

        Book book2(
            bookTitles[1],
            authors[1],
            bookIDs[1],
            publicationYears[1]
        );

        cout << "\n=== BOOK CLASS DEMONSTRATION ===" << endl;

        cout << "\nBook Object 1:" << endl;
        book1.displayBook();

        cout << "\nBook Object 2:" << endl;
        book2.displayBook();

        cout << "\nGetter demonstration: "
            << book1.getTitle() << endl;
    }
    else {
        cout << "\nNot enough books loaded to demonstrate "
            << "two Book objects." << endl;
    }
   

    // =================================
    // Choose user role
    // =================================

    int roleChoice;

    cout << "\n=== SELECT USER ROLE ===" << endl;
    cout << "1. Admin" << endl;
    cout << "2. Regular User" << endl;
    cout << "Choose a role:";

    while (!(cin >> roleChoice) ||
            (roleChoice != 1 && roleChoice != 2)) {

        cout << "Invalid choice. Please enter 1 or 2: ";

        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }

    // =================================
    // Create the selected user
    // =================================

    if (roleChoice == 1) {
        
        Admin currentUser(userName);

        cout << "\nLogged in as ADMIN." << endl;

        int choice = 0;

        while (choice != 8) {
            cout << "\n=== MY BOOK TRACKER ===" << endl;
            cout << "User: "
                << currentUser.getUsername() << endl;

            cout << "Role: Admin" << endl;

            cout << "1. Add Book" << endl;
            cout << "2. View Books" << endl;
            cout << "3. Search Books" << endl;
            cout << "4. Remove Book" << endl;
            cout << "5. Show First Year Through Pointer" << endl;
            cout << "6. Calculate Average Publication Year" << endl;
            cout << "7. AI Book Recommendation Assistant" << endl;
            cout << "8. Exit" << endl;

            cout << "Choose an option: ";

            if (!(cin >> choice) || choice < 1 || choice > 8) {
                cout << "Invalid input."
                    << "Enter a number from 1 to 8."
                    << endl;
                
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                continue;
            }

            switch (choice) {

                case 1:
                    currentUser.addRecord();

                    addBook(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );

                    saveBooksToFile(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );
                    break;

                case 2:
                    viewBooks(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );
                    break;

                case 3:
                    searchBooks(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );
                    break;

                case 4:
                    currentUser.deleteRecord();

                    removeBook(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );

                    saveBooksToFile(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );
                    break;

                case 5: {

                    if (bookCount == 0) {
                        cout << "There are no books yet."
                            << endl;
                    }
                    else {

                        int* yearPtr =
                            &publicationYears[0];

                        cout
                            << "First publication year "
                            << "Through pointer: "
                            << *yearPtr
                            << endl;
                    }

                    break;

                }

                case 6:
                    calculateAverageYear(
                        publicationYears,
                        bookCount
                    );
                    break;

                case 7:
                    recommendBooks(
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );

                    break;

                case 8:
                    cout << "Goodbye! Thanks for using "
                        << applicationName << "." << endl;
                    break;
            }
        }
    }

    else {

        RegularUser currentUser(userName);

        cout << "\nLogged in as REGULAR USER."
            << endl;

        int choice = 0;

        while (choice != 6) {

            cout << "\n=== MY BOOK TRACKER ===" << endl;
            cout << "User: "
                << currentUser.getUsername() << endl;

            cout << "Role: Regular User" << endl;

            cout << "1. View Books" << endl;
            cout << "2. Search Books" << endl;
            cout << "3. Show First Year through Pointer" << endl;
            cout << "4. Calculate Average Publication Year"
                << endl;
            cout << "5. AI Book Recommendation Assistant" << endl;
            cout << "6. Exit" << endl;

            cout << "Choose an option: ";

            if (!(cin >> choice) || choice < 1 || choice > 6) {

                cout << "Invalid input."
                    << "Enter a number from 1 to 6."
                    << endl;

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                continue;

            }

            switch (choice) {

                case 1:

                    currentUser.viewRecords();

                    viewBooks(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );

                    break;

                case 2:

                    currentUser.searchRecords();

                    searchBooks(
                        bookIDs,
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );

                    break;

                case 3: {

                    if (bookCount == 0) {
                        cout << "There are no books yet."
                            << endl;
                    }
                    else {

                        int* yearPtr =
                            &publicationYears[0];

                        cout
                            << "First publication year "
                            << "through pointer: "
                            << *yearPtr
                            << endl;
                    }

                    break;
                }

                case 4:

                    calculateAverageYear(
                        publicationYears,
                        bookCount
                    );

                    break;

                case 5:

                    recommendBooks(
                        bookTitles,
                        authors,
                        publicationYears,
                        bookCount
                    );

                    break;

                case 6:

                    cout << "Goodbye. Thanks for using "
                        << applicationName << "." << endl;

                    break;
            }
        }

    }
    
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
