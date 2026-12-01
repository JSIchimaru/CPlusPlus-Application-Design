#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include "RecordTools.h"

using namespace std;

// ================================
// Book class functions
// ================================

Book::Book(string bookTitle, string bookAuthor, int id, int year) {
	title = bookTitle;
	author = bookAuthor;
	bookID = id;
	publicationYear = year;
}

void Book::displayBook() {
	cout << "Book ID: " << bookID << endl;
	cout << "Title: " << title << endl;
	cout << "Author: " << author << endl;
	cout << "Publication Year: " << publicationYear << endl;
}

void Book::setPublicationYear(int newYear) {
	if (newYear >= MIN_PUBLICATION_YEAR &&
		newYear <= MAX_PUBLICATION_YEAR) {
		publicationYear = newYear;
	}
	else {
		cout << "Error: Invalid publication year." << endl;
	}
}

string Book::getTitle() {
	return title;
}

// ================================
// User class funtions
// ================================

User::User(string name) {
	username = name;
}

string User::getUsername() {
	return username;
}

// ================================
// Admin class functions
// ================================

Admin::Admin(string name) : User(name) {}

void Admin::addRecord() {
	cout << "Admin access: you can add books." << endl;
}

void Admin::deleteRecord() {
	cout << "Admin access: you can delete books." << endl;
}

// ================================
// Regular User class functions
// ================================

RegularUser::RegularUser(string name) : User(name) {}

void RegularUser::viewRecords() {
	cout << "Regular usee access: you can view books." << endl;
}

void RegularUser::searchRecords() {
	cout << "Regular user access: you can search for books." << endl;
}

// ================================
// General functions
// ================================

void showMessage() {
	cout << "Book Tracker system ready!" << endl;
}

// ================================
// Input validation functions
// ================================

// Prevent empty titles and author names

string getNonEmptyString(string prompt) {
	string value;

	while (true) {
		cout << prompt;
		getline(cin, value);

		if (value.find_first_not_of(" \t\r\n") != string::npos) {
			return value;
		}

		cout << "Error: This field cannot be empty. Try again."
			<< endl;
	}
}

// Validate publiation year

int getValidYear() {
	int year;

	while (true) {
		cout << "Enter publication year: ";

		if (cin >> year &&
			year >= MIN_PUBLICATION_YEAR &&
			year <= MAX_PUBLICATION_YEAR) {
			return year;
		}

		cout << "Error: Enter a year between "
			<< MIN_PUBLICATION_YEAR << " and "
			<< MAX_PUBLICATION_YEAR << "." << endl;

		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

// Validate positive numbers

int getPositiveNumber(string prompt) {
	int value;

	while (true) {
		cout << prompt;

		if (cin >> value && value > 0) {
			return value;
		}

		cout << "Error: Enter a positive whole number. Try again."
			<< endl;

		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

// ================================
// Add Book
// ================================

void addBook(
	int ids[],
	string titles[],
	string authors[],
	int years[],
	int& bookCount
) {
	if (bookCount >= MAX_BOOKS) {
		cout << "Your book list is full." << endl;
		return;
	}

	int nextID = 1;

	for (int i = 0; i < bookCount; i++) {
		if (ids[i] >= nextID) {
			nextID = ids[i] + 1;
		}
	}

	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	cout << "\n=== ADD A NEW BOOK ===" << endl;

	titles[bookCount] = getNonEmptyString("Enter book title: ");

	authors[bookCount] = getNonEmptyString("Enter author: ");

	years[bookCount] = getValidYear();

	ids[bookCount] = nextID;

	cout << "Book ID: " << ids[bookCount] << endl;

	bookCount++;

	cout << "Book added successfully." << endl;

}

// ================================
// View Books
// ================================

void viewBooks(
	int ids[],
	string titles[],
	string authors[],
	int years[],
	int bookCount
) {
	cout << "\n=== YOUR BOOKS ===" << endl;

	if (bookCount == 0) {
		cout << "No books have been added yet." << endl;
		return;
	}

	for (int i = 0; i < bookCount; i++) {
		cout << "\nBook ID: " << ids[i] << endl;
		cout << "Title: " << titles[i] << endl;
		cout << "Author: " << authors[i] << endl;
		cout << "Publication Year: " << years[i] << endl;
		cout << "------------------------" << endl;
	}
}

// ================================
// Binary Search
// ================================

int binarySearch(
	int ids[],
	int size,
	int target
) {
	int left = 0;
	int right = size - 1;

	while (left <= right) {
		
		int mid = left + (right - left) / 2;

		if (ids[mid] == target) {
			return mid;
		}

		if (ids[mid] < target) {
			left = mid + 1;
		}

		else {
			right = mid - 1;
		}
	}

	return -1;
}

// ================================
// Search Books
// ================================

void searchBooks(
	int ids[],
	string titles[],
	string authors[],
	int years[],
	int bookCount
) {
	if (bookCount == 0) {
		cout << "There are no books to search." << endl;
		return;
	}

	int targetID = getPositiveNumber(
		"Enter the Book ID to search for: "
	);

	int result = binarySearch(ids, bookCount, targetID);

	if (result != -1) {
		cout << "\nBook found!" << endl;
		cout << "Book ID: " << ids[result] << endl;
		cout << "Title: " << titles[result] << endl;
		cout << "Author: " << authors[result] << endl;
		cout << "Publication Year: " << years[result] << endl;
	}
	else {
		cout << "Book ID " << targetID
			<< " was not found." << endl;
	}
}

// ================================
// Remove Book
// ================================

void removeBook(
	int ids[],
	string titles[],
	string authors[],
	int years[],
	int& bookCount
) {
	if (bookCount == 0) {
		cout << "There are no books to remove." << endl;
		return;
	}

	int targetID = getPositiveNumber(
		"Enter the Book ID to remove: "
	);

	int result = binarySearch(ids, bookCount, targetID);

	if (result == -1) {
		cout << "Book ID " << targetID
			<< " was not found." << endl;
		return;
	}

	for (int i = result; i < bookCount - 1; i++) {
		ids[i] = ids[i + 1];
		titles[i] = titles[i + 1];
		authors[i] = authors[i + 1];
		years[i] = years[i + 1];
	}

	bookCount--;

	cout << "Book removed successfully." << endl;
}

// ================================
// Calculate Average Year
// ================================

void calculateAverageYear(
	int years[],
	int bookCount
) {
	if (bookCount == 0) {
		cout << "There are no books to calculate." << endl;
		return;
	}

	int total = 0;

	for (int i = 0; i < bookCount; i++) {
		total += years[i];
	}

	double average =
		static_cast<double>(total) / bookCount;

	cout << "Average publication year: "
		<< average << endl;
}

// ================================
// Mock AI Book Recommendation
// ================================

void recommendBooks(
	string titles[],
	string authors[],
	int years[],
	int bookCount
) {
	cout << "\n=== AI BOOK RECOMMENDATION ASSISTANT ==="
		<< endl;

	if (bookCount == 0) {
		cout << "Add some books before requesting recommendations."
			<< endl;
		return;
	}

	cout << "\nAnalyzing your current book collection..."
		<< endl;

	cout << "Books analyzed: " << bookCount << endl;

	// Simulated recommendation analysis

	bool fantasyFound = false;
	bool classicFound = false;

	for (int i = 0; i < bookCount; i++) {

		if (titles[i].find("Harry Potter") != string::npos ||
			titles[i].find("Lord of the Rings") != string::npos ||
			titles[i].find("Hobbit") != string::npos) {

			fantasyFound = true;
		}

		if (titles[i] == "War and Peace" ||
			titles[i] == "The Odyssey" ||
			titles[i] == "Atlas Shrugged") {

			classicFound = true;
		}
	}

	cout << "\n=== RECOMMENDATIONS ===" << endl;

	if (fantasyFound) {
		cout << "\n1. The Hobbit" << endl;
		cout << "   Author: J.R.R. Tolkien" << endl;
		cout << "   Reason: Your collection includes fantasy "
			<< "adventure books." << endl;

		cout << "\n2. The Chronicles of Narnia" << endl;
		cout << "   Author: C.S. Lewis" << endl;
		cout << "   Reason: Another fantasy series that may "
			<< "interest you." << endl;
	}

	if (classicFound) {
		cout << "\n3. The Great Gatsby" << endl;
		cout << "   Author: F. Scott Fitzgerald" << endl;
		cout << "   Reason: Your collection includes classic "
			<< "literature." << endl;
	}

	if (!fantasyFound && !classicFound) {
		cout << "Consider exploring classic literature, "
			<< "fantasy, or adventure books." << endl;
	}

	cout << "\nMock AI analysis complete." << endl;
	cout << "These are simulated recommendations, not results "
		<< "from a live AI service." << endl;
}

void saveBooksToFile(
	int ids[],
	string titles[],
	string authors[],
	int years[],
	int bookCount
) {
	ofstream MyFile("books.csv");

	if (!MyFile.is_open()) {
		cout << "Error: Could not save books.csv." << endl;
		return;
	}

	MyFile << "title,author,publicationYear" << endl;

	for (int i = 0; i < bookCount; i++) {
		MyFile << titles[i] << ","
			<< authors[i] << ","
			<< years[i] << endl;
	}

	MyFile.close();

	cout << "Books successfully saved to books.csv." << endl;
}