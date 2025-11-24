# Library Management System 📚

A complete console-based Library Management System developed in **C**. This project was created to demonstrate proficiency in software engineering concepts, modular programming, file handling, and data structures.

## 🚀 Features

### 📖 Book Management

* **Register Book:** Add new books with details like title, author, publisher, year, and copies.
* **List Books:** View all available books and their stock status.
* **Search:** Simple search by title/author and advanced search with multiple criteria filters.

### 👥 User Management

* **Register User:** Add new library members (students/users).
* **Track Users:** List and search for registered users by ID or Name.

### 🔄 Circulation System

* **Loans:** Issue books to users with automatic due date calculation (7 days).
* **Returns:** Process book returns and update stock automatically.
* **Renewals:** Extend the loan period for an additional 7 days.
* **Active Loans:** View a real-time list of books currently issued.

### 📊 Reports

* **Popularity:** View the top 5 most borrowed books.
* **Overdue:** Check for users with overdue books based on the current date.

<br>

## 🛠️ Technical Details

* **Language:** C (Standard C89/ANSI C compatible)
* **Architecture:** Modular design with separate source (`src/`) and header (`include/`) files.
* **Persistence:** All data (books, users, loans) is automatically saved to text files in a `data/` directory.
* **Compatibility:** Cross-platform code (Windows/Linux) with specific handling for screen clearing and file paths.

<br>

## 💻 How to Compile and Run

### Prerequisites

You need a C compiler like **GCC** installed on your system.

### Compiling via Terminal

Navigate to the project root directory and run:

```bash
gcc src/main.c src/menu.c src/utils.c src/book.c src/user.c src/loan.c -o LibrarySystem
```
### Running

* **Windows:** ```LibrarySystem.exe```
* **Linux/Mac:** ```./LibrarySystem```

> Nota: O sistema criará automaticamente uma pasta **data/** para armazenar seus arquivos de dados na primeira execução.

<br>

## 📂 Project Structure

<br>

```
LibrarySystem/
│
├── include/          # Header files (.h)
│   ├── book.h
│   ├── user.h
│   ├── loan.h
│   ├── menu.h
│   └── utils.h
│
├── src/              # Source code (.c)
│   ├── main.c
│   ├── book.c
│   ├── user.c
│   ├── loan.c
│   ├── menu.c
│   └── utils.c
│
└── data/             # Data storage (generated automatically)
    ├── books.txt
    ├── users.txt
    └── loans.txt
```
<br>

## 📝 License


### This project is for educational purposes. Feel free to fork, modify, and use it for learning!