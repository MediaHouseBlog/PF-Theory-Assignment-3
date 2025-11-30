#include <stdio.h>
#include <string.h>

struct empInfo {
    int empID;
    char name[40];
    char designation[40];
    float salary;
};

void enterData(struct empInfo *info, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("\n--- Enter Details for Employee %d ---\n", i + 1);
        printf("Enter Employee ID: ");
        scanf("%d", &info[i].empID);
        
        printf("Enter Employee Name: ");
        scanf(" %[^\n]", info[i].name); 
        
        printf("Enter Employee Designation: ");
        scanf(" %[^\n]", info[i].designation);
        
        printf("Enter Employee Salary: ");
        scanf("%f", &info[i].salary);
    }
}

void displayEmployees(struct empInfo *info, int n) {
    int i;
    printf("\n%-10s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("----------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-10d %-20s %-20s %.2f\n", info[i].empID, info[i].name, info[i].designation, info[i].salary);
    }
}

void findHighestSalary(struct empInfo *info, int n) {
    int i;
    float highest = info[0].salary;
    int index = 0;
    
    for (i = 1; i < n; i++) {
        if (info[i].salary > highest) {
            highest = info[i].salary;
            index = i;
        }
    }
    
    printf("\n--- Highest Salary Employee ---\n");
    printf("ID: %d\n", info[index].empID);
    printf("Name: %s\n", info[index].name);
    printf("Designation: %s\n", info[index].designation);
    printf("Salary: %.2f\n", info[index].salary);
}

void searchByIDOrName(struct empInfo *info, int n) {
    int choice;
    do {
        printf("\n--- Search Menu ---\n");
        printf("1. Search By Name\n2. Search By ID\n3. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        int reqIndex = -1;
        
        switch (choice) {
            case 1: {
                int i;
                char searchName[40];
                printf("Enter Name to Search: ");
                scanf(" %[^\n]", searchName);
                
                for (i = 0; i < n; i++) {
                    if (strcmp(info[i].name, searchName) == 0) {
                        reqIndex = i;
                        break;
                    }
                }
                break;
            }
            case 2: {
                int i;
                int searchID;
                printf("Enter ID to Search: ");
                scanf("%d", &searchID);
                
                for (i = 0; i < n; i++) {
                    if (info[i].empID == searchID) {
                        reqIndex = i;
                        break;
                    }
                }
                break;
            }
            case 3:
                return;
            default:
                printf("Invalid Choice\n");
                continue;
        }

        if (choice == 1 || choice == 2) {
            if (reqIndex != -1) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n", 
                       info[reqIndex].empID, info[reqIndex].name, 
                       info[reqIndex].designation, info[reqIndex].salary);
            } else {
                printf("Employee Not Found.\n");
            }
        }
    } while (choice != 3);
}

void salaryBonus(struct empInfo *info, int n, float threshold) {
    int i, count = 0;
    for (i = 0; i < n; i++) {
        if (info[i].salary < threshold) {
            info[i].salary += (info[i].salary * 0.10); 
            count++;
        }
    }
    
    if (count == 0) {
        printf("No employees found below %.2f threshold.\n", threshold);
    } else {
        printf("Bonus applied to %d employees.\n", count);
    }
}

int main() {
    int n, choice;
    printf("How Many Employees Are There? ");
    scanf("%d", &n);

    struct empInfo info[n];
    
    enterData(info, n);
    
    do {
        printf("\n--- Main Menu ---\n");
        printf("1. Display Employees\n2. Find Highest Salary\n3. Search Employee\n4. Give 10%% Bonus\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayEmployees(info, n);
                break;
            case 2:
                findHighestSalary(info, n);
                break;
            case 3:
                searchByIDOrName(info, n);
                break;
            case 4: {
                float threshold;
                printf("Enter Threshold Salary: ");
                scanf("%f", &threshold);
                salaryBonus(info, n, threshold);
                break;
            }
            case 5:
                printf("Exiting Program...\n");
                break;
            default:
                printf("Invalid Choice\n");
                break;
        }
    } while (choice != 5);
    
    return 0;
}

/*
    EXPLANATION: Modifying Salaries using Pass-by-Reference

    In C, when we pass an array of structures (like 'info') to a function, it decays into
    a pointer to the first element. This means we are naturally passing the data "by reference".
    
    In the salaryBonus function:
    void salaryBonus(struct empInfo *info, int n, float threshold)
    
    The 'info' parameter points directly to the original memory location allocated in main().
    Therefore, when we execute:
    info[i].salary += (info[i].salary * 0.10);
    
    We are modifying the actual data in the main function, not a copy. This ensures that
    the salary updates persist after the function returns, satisfying the requirement to 
    update salaries directly.
*/
