# Library Management System

**GitHub Repository:** [library-management](https://github.com/izharishfaq09-star/library-management)

## About the Project

Library Management System is a C++ console program for managing a small library. It lets the user keep book and student records, issue and return books, manage reservations, and view borrowing history. The program saves information in text files so it can load the records the next time it runs.

## Main Features

- Add, display, update, delete, and search book records.
- Add, display, update, delete, and search student records.
- Issue available books to registered students and set due dates.
- Return books and view loan history.
- Add reservations for unavailable books. Reservations are handled in first-in, first-out order.
- View recent actions.
- Sort books, students, and transactions.
- Save and load library data using text files.

## Data Structures Used

- **Singly linked lists** store book and student records.
- **Hash tables** support searching books and students by ID.
- **Binary search tree** supports searching and displaying books by title.
- **Queue** keeps book reservations in first-in, first-out order.
- **Stack** stores recent actions.
- **Merge sort** sorts records.
- **Binary search** searches for a book by ID.

## Requirements

You need a C++11-or-newer compiler, such as GCC, MinGW, Clang, or MSVC, and a terminal or command prompt.

## Compile and Run

Open a terminal in the folder containing `library_management.cpp`.

With GCC or MinGW, compile the program:

```bash
g++ -std=c++11 -Wall -Wextra library_management.cpp -o library_management
