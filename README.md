# Library Management System

**GitHub Repository:**  
https://github.com/izharishfaq09-star/library-management

## 1. Project Introduction

Library Management System is a menu-driven C++ console application for managing a small library. It helps the user keep records of books and students, issue and return books, manage reservations, and view borrowing history.

The program stores its data in local text files. When the program is run again from the same folder, it can load the saved records.

## 2. Project Objectives

- Manage book and student records from a numbered menu.
- Keep track of which books are available or issued.
- Record book issue dates, due dates, and return dates.
- Allow students to reserve books that are unavailable.
- Demonstrate the use of data structures and sorting and searching algorithms in C++.
- Save library data between program runs.

## 3. Main Features

### Book management
- Add a book with an ID, title, author, category, and publication.
- Display, update, delete, and search book records.
- Display books alphabetically by title.
- Sort books by title or author.
- Search for a book by ID using binary search.

### Student management
- Add a student with an ID, name, and contact information.
- Display, update, delete, and search student records.
- Sort students by name.

### Book loans and returns
- Issue an available book to a registered student.
- Enter a due date when issuing a book.
- Return an issued book and record its return date.
- View transaction and borrowing history.
- Prevent deleting a book that is currently issued.
- Prevent deleting a student who has an active loan.

### Reservations and action history
- Add a reservation when a book is unavailable.
- Process reservations in first-in, first-out order.
- When a reserved book is returned, offer it to the next student in the queue.
- View recent actions recorded by the program.

## 4. Data Structures and Algorithms

- **Singly linked lists:** Store the main book and student records.
- **Hash tables:** Search books and students by ID.
- **Binary search tree:** Search book titles and display titles alphabetically.
- **Queue:** Store reservations in first-in, first-out order.
- **Stack:** Keep a history of recent actions.
- **Merge sort:** Sort books, students, and transactions.
- **Binary search:** Search for a book by ID in sorted book data.

## 5. Requirements

- A C++11 or newer compiler, such as GCC, MinGW, Clang, or MSVC.
- A terminal or command prompt.
- The source file `library_management.cpp`.

## 6. How to Compile and Run

Open a terminal in the folder containing `library_management.cpp`.

### GCC or MinGW

Compile the program:

```bash
g++ -std=c++11 -Wall -Wextra library_management.cpp -o library_management
