#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_ID_LENGTH 20
#define FILENAME "students.txt"

// Structure to represent a student
struct Student {
    char id[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
    char course[MAX_NAME_LENGTH];
};

// Global array to store students
struct Student students[MAX_STUDENTS];
int studentCount = 0;

// Function prototypes
void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void saveToFile();
void loadFromFile();
void displayMenu();
int findStudentById(const char *id);
int validateStudentId(const char *id);

int main() {
    int choice;
    
    // Load existing data from file
    loadFromFile();
    
    printf("\n=== STUDENT DATABASE MANAGEMENT SYSTEM ===\n");
    
    while (1) {
        displayMenu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                saveToFile();
                printf("\nData saved successfully. Exiting...\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

void displayMenu() {
    printf("\n----------------------------------------");
    printf("\n1. Add Student");
    printf("\n2. View All Students");
    printf("\n3. Search Student");
    printf("\n4. Update Student");
    printf("\n5. Delete Student");
    printf("\n6. Save and Exit");
    printf("\n----------------------------------------");
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("\nDatabase is full! Cannot add more students.\n");
        return;
    }
    
    struct Student newStudent;
    
    printf("\n--- Add New Student ---\n");
    printf("Enter Student ID (Format: AP25/AP24/AP23/AP22 followed by digits): ");
    getchar(); // Clear input buffer
    fgets(newStudent.id, MAX_ID_LENGTH, stdin);
    newStudent.id[strcspn(newStudent.id, "\n")] = 0; // Remove newline
    
    // Validate ID format
    if (!validateStudentId(newStudent.id)) {
        printf("\nInvalid ID format! ID must be in format:\n");
        printf("  - AP25XXXXXXXXX for 1st year students\n");
        printf("  - AP24XXXXXXXXX for 2nd year students\n");
        printf("  - AP23XXXXXXXXX for 3rd year students\n");
        printf("  - AP22XXXXXXXXX for 4th year students\n");
        printf("Example: AP24123456789, AP25123456789\n");
        return;
    }
    
    // Check if ID already exists
    if (findStudentById(newStudent.id) != -1) {
        printf("\nStudent with ID %s already exists!\n", newStudent.id);
        return;
    }
    
    printf("Enter Student Name: ");
    fgets(newStudent.name, MAX_NAME_LENGTH, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0; // Remove newline
    
    printf("Enter Age: ");
    scanf("%d", &newStudent.age);
    
    printf("Enter GPA: ");
    scanf("%f", &newStudent.gpa);
    
    printf("Enter Course: ");
    getchar(); // Clear input buffer
    fgets(newStudent.course, MAX_NAME_LENGTH, stdin);
    newStudent.course[strcspn(newStudent.course, "\n")] = 0; // Remove newline
    
    students[studentCount] = newStudent;
    studentCount++;
    
    printf("\nStudent added successfully!\n");
    saveToFile();
}

void viewAllStudents() {
    if (studentCount == 0) {
        printf("\nNo students in the database!\n");
        return;
    }
    
    printf("\n--- All Students ---\n");
    printf("%-15s %-20s %-10s %-10s %-20s\n", "ID", "Name", "Age", "GPA", "Course");
    printf("--------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < studentCount; i++) {
        printf("%-15s %-20s %-10d %-10.2f %-20s\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa, 
               students[i].course);
    }
}

void searchStudent() {
    char searchId[MAX_ID_LENGTH];
    int index;
    
    if (studentCount == 0) {
        printf("\nNo students in the database!\n");
        return;
    }
    
    printf("\n--- Search Student ---\n");
    printf("Enter Student ID to search: ");
    getchar(); // Clear input buffer
    fgets(searchId, MAX_ID_LENGTH, stdin);
    searchId[strcspn(searchId, "\n")] = 0; // Remove newline
    
    index = findStudentById(searchId);
    
    if (index != -1) {
        printf("\nStudent Found:\n");
        printf("ID: %s\n", students[index].id);
        printf("Name: %s\n", students[index].name);
        printf("Age: %d\n", students[index].age);
        printf("GPA: %.2f\n", students[index].gpa);
        printf("Course: %s\n", students[index].course);
    } else {
        printf("\nStudent with ID %s not found!\n", searchId);
    }
}

void updateStudent() {
    char updateId[MAX_ID_LENGTH];
    int index;
    int choice;
    
    if (studentCount == 0) {
        printf("\nNo students in the database!\n");
        return;
    }
    
    printf("\n--- Update Student ---\n");
    printf("Enter Student ID to update: ");
    getchar(); // Clear input buffer
    fgets(updateId, MAX_ID_LENGTH, stdin);
    updateId[strcspn(updateId, "\n")] = 0; // Remove newline
    
    index = findStudentById(updateId);
    
    if (index == -1) {
        printf("\nStudent with ID %s not found!\n", updateId);
        return;
    }
    
    printf("\nCurrent Student Information:\n");
    printf("ID: %s\n", students[index].id);
    printf("Name: %s\n", students[index].name);
    printf("Age: %d\n", students[index].age);
    printf("GPA: %.2f\n", students[index].gpa);
    printf("Course: %s\n", students[index].course);
    
    printf("\nWhat would you like to update?\n");
    printf("1. Name\n");
    printf("2. Age\n");
    printf("3. GPA\n");
    printf("4. Course\n");
    printf("5. All Fields\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    
    getchar(); // Clear input buffer
    
    switch (choice) {
        case 1:
            printf("Enter new Name: ");
            fgets(students[index].name, MAX_NAME_LENGTH, stdin);
            students[index].name[strcspn(students[index].name, "\n")] = 0;
            break;
        case 2:
            printf("Enter new Age: ");
            scanf("%d", &students[index].age);
            break;
        case 3:
            printf("Enter new GPA: ");
            scanf("%f", &students[index].gpa);
            break;
        case 4:
            printf("Enter new Course: ");
            fgets(students[index].course, MAX_NAME_LENGTH, stdin);
            students[index].course[strcspn(students[index].course, "\n")] = 0;
            break;
        case 5:
            printf("Enter new Name: ");
            fgets(students[index].name, MAX_NAME_LENGTH, stdin);
            students[index].name[strcspn(students[index].name, "\n")] = 0;
            printf("Enter new Age: ");
            scanf("%d", &students[index].age);
            printf("Enter new GPA: ");
            scanf("%f", &students[index].gpa);
            getchar();
            printf("Enter new Course: ");
            fgets(students[index].course, MAX_NAME_LENGTH, stdin);
            students[index].course[strcspn(students[index].course, "\n")] = 0;
            break;
        default:
            printf("\nInvalid choice!\n");
            return;
    }
    
    printf("\nStudent information updated successfully!\n");
    saveToFile();
}

void deleteStudent() {
    char deleteId[MAX_ID_LENGTH];
    int index;
    char confirm;
    
    if (studentCount == 0) {
        printf("\nNo students in the database!\n");
        return;
    }
    
    printf("\n--- Delete Student ---\n");
    printf("Enter Student ID to delete: ");
    getchar(); // Clear input buffer
    fgets(deleteId, MAX_ID_LENGTH, stdin);
    deleteId[strcspn(deleteId, "\n")] = 0; // Remove newline
    
    index = findStudentById(deleteId);
    
    if (index == -1) {
        printf("\nStudent with ID %s not found!\n", deleteId);
        return;
    }
    
    printf("\nStudent to be deleted:\n");
    printf("ID: %s, Name: %s\n", students[index].id, students[index].name);
    printf("Are you sure? (y/n): ");
    getchar();
    scanf("%c", &confirm);
    
    if (confirm == 'y' || confirm == 'Y') {
        // Shift all students after the deleted one
        for (int i = index; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        printf("\nStudent deleted successfully!\n");
        saveToFile();
    } else {
        printf("\nDeletion cancelled.\n");
    }
}

int findStudentById(const char *id) {
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int validateStudentId(const char *id) {
    // Check if ID is at least 6 characters (APXX + at least 2 digits)
    if (strlen(id) < 6) {
        return 0;
    }
    
    // Check if it starts with "AP"
    if (id[0] != 'A' || id[1] != 'P') {
        return 0;
    }
    
    // Check if the year code is valid (25, 24, 23, or 22)
    if (id[2] != '2') {
        return 0;
    }
    
    // Check for valid year codes: 25 (1st year), 24 (2nd year), 23 (3rd year), 22 (4th year)
    if (id[3] != '5' && id[3] != '4' && id[3] != '3' && id[3] != '2') {
        return 0;
    }
    
    // Check if the rest are all digits
    for (int i = 4; id[i] != '\0'; i++) {
        if (!isdigit(id[i])) {
            return 0;
        }
    }
    
    return 1;
}

void saveToFile() {
    FILE *file = fopen(FILENAME, "w");
    
    if (file == NULL) {
        printf("\nError opening file for writing!\n");
        return;
    }
    
    fprintf(file, "%d\n", studentCount);
    
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "%s\n", students[i].id);
        fprintf(file, "%s\n", students[i].name);
        fprintf(file, "%d\n", students[i].age);
        fprintf(file, "%.2f\n", students[i].gpa);
        fprintf(file, "%s\n", students[i].course);
    }
    
    fclose(file);
}

void loadFromFile() {
    FILE *file = fopen(FILENAME, "r");
    
    if (file == NULL) {
        // File doesn't exist yet, start with empty database
        studentCount = 0;
        return;
    }
    
    fscanf(file, "%d\n", &studentCount);
    
    for (int i = 0; i < studentCount; i++) {
        fgets(students[i].id, MAX_ID_LENGTH, file);
        students[i].id[strcspn(students[i].id, "\n")] = 0;
        fgets(students[i].name, MAX_NAME_LENGTH, file);
        students[i].name[strcspn(students[i].name, "\n")] = 0;
        fscanf(file, "%d\n", &students[i].age);
        fscanf(file, "%f\n", &students[i].gpa);
        fgets(students[i].course, MAX_NAME_LENGTH, file);
        students[i].course[strcspn(students[i].course, "\n")] = 0;
    }
    
    fclose(file);
    printf("\nData loaded successfully from %s\n", FILENAME);
}

