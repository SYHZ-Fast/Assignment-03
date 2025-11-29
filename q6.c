#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_STUDENTS 100
#define FILENAME "members.dat"

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[10];
    char registrationDate[11];
    char dateOfBirth[11];
    char interest[10];
} Student;

Student *students = NULL;
int studentCount = 0;
int capacity = 10;

void initializeDatabase();
void loadDatabase(const char *filename);
void saveDatabase(const char *filename);
void addStudent(Student s, const char *filename);
void updateStudent(int studentID);
void deleteStudent(int studentID);
void displayAllStudents();
void generateBatchReport();
int isDuplicateID(int studentID);
void expandCapacity();
void displayMenu();
void registerNewStudent();
void freeDatabase();

void initializeDatabase() {
    students = (Student*)malloc(capacity * sizeof(Student));
    if (!students) {
        fprintf(stderr, "Error: Failed to allocate memory for student database\n");
        exit(1);
    }
    studentCount = 0;
}

void expandCapacity() {
    int newCapacity = capacity * 2;
    Student *temp = (Student*)realloc(students, newCapacity * sizeof(Student));
    if (!temp) {
        fprintf(stderr, "Error: Failed to expand database capacity\n");
        return;
    }
    students = temp;
    capacity = newCapacity;
    printf("Database capacity expanded to %d students\n", capacity);
}

int isDuplicateID(int studentID) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID) {
            return 1;
        }
    }
    return 0;
}

void loadDatabase(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("No existing database found. Starting fresh.\n");
        return;
    }
    
    Student temp;
    studentCount = 0;
    
    while (fread(&temp, sizeof(Student), 1, file) == 1) {
        if (studentCount >= capacity) {
            expandCapacity();
        }
        students[studentCount++] = temp;
    }
    
    fclose(file);
    printf("Loaded %d student records from database\n", studentCount);
}

void saveDatabase(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s' for writing: %s\n", 
                filename, strerror(errno));
        return;
    }
    
    for (int i = 0; i < studentCount; i++) {
        if (fwrite(&students[i], sizeof(Student), 1, file) != 1) {
            fprintf(stderr, "Error: Failed to write student record %d\n", i);
            fclose(file);
            return;
        }
    }
    
    fclose(file);
    printf("Database saved successfully (%d records)\n", studentCount);
}

void addStudent(Student s, const char *filename) {
    if (isDuplicateID(s.studentID)) {
        printf("Error: Student ID %d already exists!\n", s.studentID);
        return;
    }
    
    if (studentCount >= capacity) {
        expandCapacity();
    }
    
    students[studentCount++] = s;
    saveDatabase(filename);
    
    printf("Student registered successfully! (Total: %d)\n", studentCount);
}

void updateStudent(int studentID) {
    int index = -1;
    
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf("Error: Student ID %d not found!\n", studentID);
        return;
    }
    
    printf("\n=== Update Student Record ===\n");
    printf("Current Details:\n");
    printf("Name: %s\n", students[index].fullName);
    printf("Batch: %s\n", students[index].batch);
    printf("Membership: %s\n", students[index].membershipType);
    printf("Interest: %s\n", students[index].interest);
    
    int choice;
    printf("\nWhat to update?\n");
    printf("1. Batch\n");
    printf("2. Membership Type\n");
    printf("3. Interest\n");
    printf("Choice: ");
    scanf("%d", &choice);
    getchar();
    
    switch (choice) {
        case 1:
            printf("Enter new batch (CS/SE/Cyber Security/AI): ");
            fgets(students[index].batch, 20, stdin);
            students[index].batch[strcspn(students[index].batch, "\n")] = '\0';
            break;
        case 2:
            printf("Enter new membership type (IEEE/ACM/Both): ");
            fgets(students[index].membershipType, 10, stdin);
            students[index].membershipType[strcspn(students[index].membershipType, "\n")] = '\0';
            break;
        case 3:
            printf("Enter new interest (IEEE/ACM/Both): ");
            fgets(students[index].interest, 10, stdin);
            students[index].interest[strcspn(students[index].interest, "\n")] = '\0';
            break;
        default:
            printf("Invalid choice\n");
            return;
    }
    
    saveDatabase(FILENAME);
    printf("Student record updated successfully!\n");
}

void deleteStudent(int studentID) {
    int index = -1;
    
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        printf("Error: Student ID %d not found!\n", studentID);
        return;
    }
    
    printf("Deleting student: %s (ID: %d)\n", 
           students[index].fullName, students[index].studentID);
    
    for (int i = index; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    
    studentCount--;
    saveDatabase(FILENAME);
    printf("Student deleted successfully! (Total: %d)\n", studentCount);
}

void displayAllStudents() {
    if (studentCount == 0) {
        printf("\nNo students registered yet.\n");
        return;
    }
    
    printf("\n=== All Student Records (%d total) ===\n", studentCount);
    printf("%-10s %-25s %-15s %-12s %-12s %-12s %-10s\n", 
           "ID", "Name", "Batch", "Membership", "Reg. Date", "DOB", "Interest");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < studentCount; i++) {
        printf("%-10d %-25s %-15s %-12s %-12s %-12s %-10s\n",
               students[i].studentID,
               students[i].fullName,
               students[i].batch,
               students[i].membershipType,
               students[i].registrationDate,
               students[i].dateOfBirth,
               students[i].interest);
    }
    printf("\n");
}

void generateBatchReport() {
    char batch[20];
    char interest[10];
    
    printf("\nEnter batch (CS/SE/Cyber Security/AI) or 'ALL': ");
    fgets(batch, 20, stdin);
    batch[strcspn(batch, "\n")] = '\0';
    
    printf("Filter by interest (IEEE/ACM/Both) or 'ALL': ");
    fgets(interest, 10, stdin);
    interest[strcspn(interest, "\n")] = '\0';
    
    printf("\n=== Batch Report ===\n");
    printf("Batch: %s | Interest: %s\n", batch, interest);
    printf("%-10s %-25s %-15s %-12s %-10s\n", 
           "ID", "Name", "Batch", "Membership", "Interest");
    printf("--------------------------------------------------------------------------------\n");
    
    int count = 0;
    for (int i = 0; i < studentCount; i++) {
        int batchMatch = (strcmp(batch, "ALL") == 0 || 
                         strcmp(students[i].batch, batch) == 0);
        int interestMatch = (strcmp(interest, "ALL") == 0 || 
                            strcmp(students[i].interest, interest) == 0);
        
        if (batchMatch && interestMatch) {
            printf("%-10d %-25s %-15s %-12s %-10s\n",
                   students[i].studentID,
                   students[i].fullName,
                   students[i].batch,
                   students[i].membershipType,
                   students[i].interest);
            count++;
        }
    }
    
    printf("\nTotal matching records: %d\n\n", count);
}

void registerNewStudent() {
    Student s;
    
    printf("\n=== Register New Student ===\n");
    
    printf("Enter Student ID: ");
    scanf("%d", &s.studentID);
    getchar();
    
    if (isDuplicateID(s.studentID)) {
        printf("Error: Student ID already exists!\n");
        return;
    }
    
    printf("Enter Full Name: ");
    fgets(s.fullName, 100, stdin);
    s.fullName[strcspn(s.fullName, "\n")] = '\0';
    
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    fgets(s.batch, 20, stdin);
    s.batch[strcspn(s.batch, "\n")] = '\0';
    
    printf("Enter Membership Type (IEEE/ACM/Both): ");
    fgets(s.membershipType, 10, stdin);
    s.membershipType[strcspn(s.membershipType, "\n")] = '\0';
    
    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets(s.registrationDate, 11, stdin);
    s.registrationDate[strcspn(s.registrationDate, "\n")] = '\0';
    
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    fgets(s.dateOfBirth, 11, stdin);
    s.dateOfBirth[strcspn(s.dateOfBirth, "\n")] = '\0';
    
    printf("Enter Interest (IEEE/ACM/Both): ");
    fgets(s.interest, 10, stdin);
    s.interest[strcspn(s.interest, "\n")] = '\0';
    
    addStudent(s, FILENAME);
}

void displayMenu() {
    printf("\n=== IEEE/ACM Membership Registration Manager ===\n");
    printf("1. Register new student\n");
    printf("2. Update student record\n");
    printf("3. Delete student registration\n");
    printf("4. View all registrations\n");
    printf("5. Generate batch-wise report\n");
    printf("6. Exit\n");
    printf("Choice: ");
}

void freeDatabase() {
    if (students) {
        free(students);
        students = NULL;
    }
}

int main() {
    initializeDatabase();
    loadDatabase(FILENAME);
    
    int choice, studentID;
    
    while (1) {
        displayMenu();
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();
        
        switch (choice) {
            case 1:
                registerNewStudent();
                break;
                
            case 2:
                printf("Enter Student ID to update: ");
                scanf("%d", &studentID);
                getchar();
                updateStudent(studentID);
                break;
                
            case 3:
                printf("Enter Student ID to delete: ");
                scanf("%d", &studentID);
                deleteStudent(studentID);
                break;
                
            case 4:
                displayAllStudents();
                break;
                
            case 5:
                generateBatchReport();
                break;
                
            case 6:
                printf("Saving database and exiting...\n");
                saveDatabase(FILENAME);
                freeDatabase();
                printf("Goodbye!\n");
                return 0;
                
            default:
                printf("Invalid choice\n");
        }
    }
    
    return 0;
}