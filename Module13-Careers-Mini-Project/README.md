Module 13 career mini project
The application I submitted is a book tracking application and a culmination of almost all of the modules we've covered so far in this course. To go over the requirements, the application has a main menu system upon opening that shows the various functionalities that can be used, the options will change depending onw which role the user is. The user has access to several functions such as adding books, removing books, displaying all the books currently tracked, searching for a specific book with the ID via binary search (the search functionality the assignment asks for), a function to calculate the average publication year of the books tracked, and behind the scenes functions like saveBooksToFile that help with the performance of the application. The application uses arrays like bookIDs, titles, authors, and publicationYears to store specific pieces of information about the tracked books. Input validation is maintained through the functions getNonEmptyString, getValidYear, and getPositiveNumber as to make sure the information sent to be tracked makes sense. The admin and regular user roles have different permissions regarding the application, like for example the admin role having permission to add and remove books from the application. The original feature is the simulated AI book recommendation feature that reccomends books to track in the event you are already tracking books of a certain genre. 

file structure:
FirstApplication.cpp - contains the main application, welcome screen, csv imports, and menus
RecordTools.h - contains class definitions, constants, and function declarations
RecordTools.cpp - contains class implementation, functions, validation, searching, and recommendations
books.csv - inital book records

Module 11 presentation link: https://docs.google.com/presentation/d/1pbqLj0uD2FEBXeqieMq86v1f3DgT-WBr7rHrIbgPKQ8/edit?usp=sharing
