#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 5
#define DATABASE_FILE "members.dat"

struct Student {
    int studentID;
    char fullName[100];
    char batch[30];
    char membershipType[10];
    char registrationDate[11];
    char dateOfBirth[11];
    char interest[15];
};

struct Student* studentDatabase = NULL;
int numStudents = 0;
int databaseCapacity = 0;

void freeDatabase() {
    if (studentDatabase != NULL) {
        free(studentDatabase);
        studentDatabase = NULL;
    }
    numStudents = 0;
    databaseCapacity = 0;
}

int growDatabase() {
    int newCapacity = (databaseCapacity == 0) ? INITIAL_CAPACITY : databaseCapacity * 2;
    struct Student* newDatabase = (struct Student*)realloc(studentDatabase, newCapacity * sizeof(struct Student));

    if (newDatabase == NULL) {
        printf("Error: Memory expansion failed.\n");
        return 0;
    }

    studentDatabase = newDatabase;
    databaseCapacity = newCapacity;
    return 1;
}

int findStudentIndex(int studentID) {
    int i;
    for (i = 0; i < numStudents; i++) {
        if (studentDatabase[i].studentID == studentID) {
            return i;
        }
    }
    return -1;
}

int saveDatabase(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return 0;
    }

    if (fwrite(studentDatabase, sizeof(struct Student), numStudents, file) != numStudents) {
        printf("Error writing data to file.\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

int loadDatabase(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) return 0;

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (fileSize > 0) {
        int recordCount = fileSize / sizeof(struct Student);

        if (recordCount > databaseCapacity) {
            freeDatabase();
            databaseCapacity = recordCount + INITIAL_CAPACITY;
            studentDatabase = (struct Student*)malloc(databaseCapacity * sizeof(struct Student));
            
            if (studentDatabase == NULL) {
                printf("Error: Memory allocation failed during load.\n");
                fclose(file);
                return 0;
            }
        }
        
        if (fread(studentDatabase, sizeof(struct Student), recordCount, file) != recordCount) {
            printf("Error reading data from file.\n");
            fclose(file);
            return 0;
        }
        numStudents = recordCount;
    }

    fclose(file);
    return 1;
}

int addStudent(struct Student newStudent) {
    if (findStudentIndex(newStudent.studentID) != -1) {
        printf("Error: Student ID %d already exists.\n", newStudent.studentID);
        return 0;
    }

    if (numStudents >= databaseCapacity) {
        if (!growDatabase()) return 0;
    }

    studentDatabase[numStudents] = newStudent;
    numStudents++;

    if (!saveDatabase(DATABASE_FILE)) {
        numStudents--; 
        printf("Warning: Save failed. Data not persisted.\n");
        return 0;
    }

    return 1;
}

int updateStudent(int studentID) {
    int index = findStudentIndex(studentID);

    if (index == -1) {
        printf("Error: Student ID %d not found.\n", studentID);
        return 0;
    }

    printf("Found: %s, Batch: %s, Type: %s\n", 
           studentDatabase[index].fullName, 
           studentDatabase[index].batch, 
           studentDatabase[index].membershipType);

    printf("Enter new Batch (CS, SE, Cyber Security, AI): ");
    scanf("%29s", studentDatabase[index].batch);

    printf("Enter new Membership Type (IEEE / ACM): ");
    scanf("%9s", studentDatabase[index].membershipType);

    if (!saveDatabase(DATABASE_FILE)) {
        printf("Warning: Save failed after update.\n");
        return 0;
    }

    return 1;
}

int deleteStudent(int studentID) {
    int index = findStudentIndex(studentID);
    int i;

    if (index == -1) {
        printf("Error: Student ID %d not found.\n", studentID);
        return 0;
    }

    for (i = index; i < numStudents - 1; i++) {
        studentDatabase[i] = studentDatabase[i + 1];
    }
    numStudents--;

    if (!saveDatabase(DATABASE_FILE)) {
        printf("Warning: Save failed after deletion.\n");
        return 0;
    }

    return 1;
}

void displayAllStudents() {
    int i;
    if (numStudents == 0) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- REGISTRATIONS (%d) ---\n", numStudents);
    for (i = 0; i < numStudents; i++) {
        printf("ID: %d | Name: %s | Batch: %s | Type: %s | Interest: %s | Date: %s\n",
               studentDatabase[i].studentID,
               studentDatabase[i].fullName,
               studentDatabase[i].batch,
               studentDatabase[i].membershipType,
               studentDatabase[i].interest,
               studentDatabase[i].registrationDate);
    }
    printf("--------------------------\n");
}

void generateBatchWiseReports() {
    char targetBatch[30];
    char targetInterest[15];
    int i;
    int count = 0;

    printf("Enter Batch (CS, SE, Cyber Security, AI): ");
    scanf("%29s", targetBatch);
    printf("Enter Interest (IEEE, ACM, Both): ");
    scanf("%14s", targetInterest);

    printf("\n--- REPORT: %s interested in %s ---\n", targetBatch, targetInterest);
    
    for (i = 0; i < numStudents; i++) {
        struct Student s = studentDatabase[i];
        if (strcmp(s.batch, targetBatch) == 0 && strcmp(s.interest, targetInterest) == 0) {
            printf("ID: %d | Name: %s | Type: %s\n", s.studentID, s.fullName, s.membershipType);
            count++;
        }
    }
    
    printf("-----------------------------------\n");
    printf("Total records: %d\n", count);
}

void registerNewStudent() {
    struct Student s;
    int input_status;

    printf("\n--- Register Student ---\n");
    printf("Enter ID: ");
    input_status = scanf("%d", &s.studentID);
    
    if (input_status != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    printf("Enter Full Name: ");
    fgets(s.fullName, 100, stdin);
    s.fullName[strcspn(s.fullName, "\n")] = 0;

    printf("Enter Batch (CS, SE, Cyber Security, AI): ");
    scanf("%29s", s.batch);

    printf("Enter Membership (IEEE / ACM): ");
    scanf("%9s", s.membershipType);

    printf("Enter Reg Date (YYYY-MM-DD): ");
    scanf("%10s", s.registrationDate);

    printf("Enter DOB (YYYY-MM-DD): ");
    scanf("%10s", s.dateOfBirth);

    printf("Enter Interest (IEEE / ACM / Both): ");
    scanf("%14s", s.interest);

    if (addStudent(s)) {
        printf("Registered: %s\n", s.fullName);
    }
}

void runStressTest() {
    int i;
    char *batches[] = {"CS", "SE", "Cyber Security", "AI"};
    char *interests[] = {"IEEE", "ACM", "Both"};
    int initialCount = numStudents;

    printf("\n--- Stress Test: Adding 25 Students ---\n");

    for (i = 0; i < 25; i++) {
        struct Student s;
        s.studentID = 2000 + i + initialCount;
        sprintf(s.fullName, "Student_%d", s.studentID);
        strcpy(s.batch, batches[i % 4]);
        strcpy(s.membershipType, (i % 2 == 0) ? "IEEE" : "ACM");
        strcpy(s.registrationDate, "2025-01-01");
        strcpy(s.dateOfBirth, "2000-01-01");
        strcpy(s.interest, interests[i % 3]);
        
        if (!addStudent(s)) printf("X");
    }
    printf("\nAdded 25 students.\n");
    
    printf("--- Stress Test: Deleting 8 Students ---\n");
    for (i = 0; i < 8; i++) {
        if (numStudents == 0) break;
        int idx = (i * 3) % numStudents;
        deleteStudent(studentDatabase[idx].studentID);
    }
    printf("Deleted 8 students.\n");

    printf("--- Stress Test: Updating 5 Students ---\n");
    for (i = 0; i < 5; i++) {
        if (numStudents == 0) break;
        int idx = (i * 2) % numStudents;
        strcpy(studentDatabase[idx].batch, "AI");
        strcpy(studentDatabase[idx].membershipType, "ACM");
    }
    saveDatabase(DATABASE_FILE);
    printf("Updated 5 students.\n");
    
    displayAllStudents();
}

int main() {
    int choice;
    int id;

    loadDatabase(DATABASE_FILE);

    do {
        printf("\n1. Register Student\n2. Update Student\n3. Delete Student\n4. View All\n5. Generate Reports\n6. Stress Test\n0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = -1;
            while (getchar() != '\n');
        }

        switch (choice) {
            case 1:
                registerNewStudent();
                break;
            case 2:
                printf("Enter ID to update: ");
                scanf("%d", &id);
                updateStudent(id);
                break;
            case 3:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id);
                break;
            case 4:
                displayAllStudents();
                break;
            case 5:
                generateBatchWiseReports();
                break;
            case 6:
                runStressTest();
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);

    freeDatabase();
    return 0;
}