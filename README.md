# Student Database Management System

A simple command-line student database management system written in C. This program allows you to manage student records with basic CRUD (Create, Read, Update, Delete) operations.

## 📋 Table of Contents

- [Features](#features)
- [Requirements](#requirements)
- [Installation](#installation)
- [Compilation](#compilation)
- [Usage](#usage)
- [Menu Options](#menu-options)
- [Data Structure](#data-structure)
- [File Storage](#file-storage)
- [Project Structure](#project-structure)
- [Limitations](#limitations)
- [Example Usage](#example-usage)
- [Troubleshooting](#troubleshooting)

## ✨ Features

- **Add Student**: Add new students with ID, name, age, GPA, and course
- **View All Students**: Display all students in a formatted table
- **Search Student**: Find a student by their ID
- **Update Student**: Modify student information (name, age, GPA, course, or all fields)
- **Delete Student**: Remove a student from the database
- **Persistent Storage**: Data is automatically saved to and loaded from `students.txt`
- **Input Validation**: Prevents duplicate IDs and validates user input
- **Auto-save**: Changes are automatically saved to file

## 🔧 Requirements

- **Compiler**: GCC (GNU Compiler Collection) or any C compiler
- **Operating System**: Windows, Linux, or macOS
- **Memory**: Minimal (program uses static array storage)

## 📦 Installation

1. Clone or download this repository
2. Ensure you have GCC installed on your system
   - **Windows**: Install [MinGW-w64](https://www.mingw-w64.org/) or use [MSYS2](https://www.msys2.org/)
   - **Linux**: Usually pre-installed, or install via `sudo apt-get install gcc`
   - **macOS**: Install Xcode Command Line Tools: `xcode-select --install`

## 🔨 Compilation

### Method 1: Using GCC directly

**On Linux/macOS:**
```bash
gcc student_db.c -o student_db
```

**On Windows:**
```bash
gcc student_db.c -o student_db.exe
```

### Method 2: Using Makefile

**On Linux/macOS:**
```bash
make
```

**On Windows:**
```bash
make windows
```

### Compilation with additional flags (recommended):
```bash
gcc -Wall -Wextra -std=c11 student_db.c -o student_db
```

## 🚀 Usage

Run the compiled program:

**On Linux/macOS:**
```bash
./student_db
```

**On Windows:**
```bash
student_db.exe
```

The program will automatically load existing data from `students.txt` if it exists, or create a new database if the file doesn't exist.

## 📋 Menu Options

1. **Add Student** - Add a new student to the database
   - Requires unique Student ID
   - Validates for duplicate IDs
   - Prompts for name, age, GPA, and course

2. **View All Students** - Display all students in a table format
   - Shows all student records in a formatted table
   - Displays ID, Name, Age, GPA, and Course

3. **Search Student** - Search for a student by ID
   - Enter student ID to find and display student details
   - Shows complete student information if found

4. **Update Student** - Update student information
   - Search by ID first
   - Options to update: Name, Age, GPA, Course, or All Fields
   - Changes are saved automatically

5. **Delete Student** - Remove a student from the database
   - Search by ID
   - Confirmation prompt before deletion
   - Automatically saves after deletion

6. **Save and Exit** - Save all data and exit the program
   - Ensures all data is saved to file
   - Safely exits the program

## 📊 Data Structure

Each student record contains:
- **ID**: Unique identifier (string) - Required, must be unique and follow specific format:
  - **AP25XXXXXXXXX** for 1st year students
  - **AP24XXXXXXXXX** for 2nd year students
  - **AP23XXXXXXXXX** for 3rd year students
  - **AP22XXXXXXXXX** for 4th year students
  - Where XXXXXXXXX are digits (e.g., AP24123456789)
- **Name**: Student's full name (string, max 50 characters)
- **Age**: Student's age (integer)
- **GPA**: Grade Point Average (float, typically 0.0-4.0)
- **Course**: Course name (string, max 50 characters)

### Student Structure in Code:
```c
struct Student {
    char id[MAX_ID_LENGTH];      // Format: AP25/AP24/AP23/AP22 + digits
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
    char course[MAX_NAME_LENGTH];
};
```

## 💾 File Storage

All student data is stored in `students.txt` in the same directory as the program. 

**File Format:**
- First line: Number of students
- For each student:
  - Student ID
  - Name
  - Age
  - GPA
  - Course

**Storage Behavior:**
- Data is automatically loaded when the program starts
- Data is saved automatically after any modification (add, update, delete)
- Manual save option available when exiting (option 6)

## 📁 Project Structure

```
.
├── student_db.c      # Main source code file
├── student_db.exe    # Compiled executable (Windows)
├── students.txt      # Data file (created automatically)
├── Makefile         # Build configuration
└── README.md        # This file
```

## ⚠️ Limitations

- **Maximum Capacity**: 100 students can be stored in the database
- **String Length**: Maximum name/course length is 50 characters, ID length is 20 characters
- **ID Format**: Student ID must follow the format:
  - AP25XXXXXXXXX (1st year)
  - AP24XXXXXXXXX (2nd year)
  - AP23XXXXXXXXX (3rd year)
  - AP22XXXXXXXXX (4th year)
- **ID Uniqueness**: Student ID must be unique (duplicate IDs are rejected)
- **Storage**: Uses in-memory array (not suitable for very large datasets)
- **No Backup**: No automatic backup feature (manual backup of `students.txt` recommended)

## 💡 Future Enhancements

Potential improvements that could be added:
- Sorting functionality (by ID, name, GPA, etc.)
- Export to CSV/JSON format
- Backup and restore functionality
- Search by name (not just ID)
- Data validation for GPA range (0.0-4.0)
- Statistics (average GPA, total students, etc.)

## Example Usage

```
=== STUDENT DATABASE MANAGEMENT SYSTEM ===

----------------------------------------
1. Add Student
2. View All Students
3. Search Student
4. Update Student
5. Delete Student
6. Save and Exit
----------------------------------------

Enter your choice: 1

--- Add New Student ---
Enter Student ID (Format: AP25/AP24/AP23/AP22 followed by digits): AP24123456789
Enter Student Name: John Doe
Enter Age: 20
Enter GPA: 3.5
Enter Course: Computer Science

Student added successfully!
```

