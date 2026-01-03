# Library Management System

A simple console-based Library Management System built in modern C++.

## Features
- Add, search, update, and delete books
- Search by book ID or partial title match
- Display all books
- Data persistence: automatically saves/loads books from `data/library.txt`
- Uses smart pointers (`unique_ptr`) for memory safety
- Exception handling for duplicate IDs, missing books, etc.

## Project Structure
.
├── main.cpp              # Main program with menu
├── Makefile              # Build script
├── include/
│   ├── Book.h            # Book class
│   └── Library.h         # Library class with all operations
└── data/
    └── library.txt       # Auto-generated data file
    
                  ## How to Build & Run

### Using Makefile

```bash
make          # builds libApp
./libApp      # run (or libApp.exe on Windows)
make clean    # remove executable

Direct compile
Bashg++ main.cpp -Iinclude -std=c++17 -o test

Usage
Run the program and use the menu:

    Add Book
    Search by ID
    Search by Title (partial match)
    Display All
    Update Quantity
    Delete Book
    Exit (saves data automatically)

Data is saved to data/library.txt on exit and loaded on start.

Enjoy! 📚
