#include <stdio.h>
#include <stdlib.h>

#define FILE_NAME "students.dat"

struct Student {
    int roll;
    char name[50];
    float m1, m2, m3;
    float total;
};

// Function to add student
void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");
    struct Student s;

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter marks for 3 subjects:\n");
    printf("Subject 1: ");
    scanf("%f", &s.m1);
    printf("Subject 2: ");
    scanf("%f", &s.m2);
    printf("Subject 3: ");
    scanf("%f", &s.m3);

    s.total = s.m1 + s.m2 + s.m3;

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Record added successfully!\n");
}

// Function to display students
void displayStudents() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Student s;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nRoll No: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f, %.2f, %.2f", s.m1, s.m2, s.m3);
        printf("\nTotal: %.2f\n", s.total);
    }

    fclose(fp);
}

// Function to generate rank list
void generateRankList() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Student s[100];
    int count = 0;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    // Read all records into array
    while (fread(&s[count], sizeof(struct Student), 1, fp)) {
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nNo data to rank!\n");
        return;
    }

    // Sort students based on total marks (descending)
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (s[i].total < s[j].total) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\n--- Rank List ---\n");

    for (int i = 0; i < count; i++) {
        printf("\nRank %d", i + 1);
        printf("\nRoll No: %d", s[i].roll);
        printf("\nName: %s", s[i].name);
        printf("\nTotal Marks: %.2f\n", s[i].total);
    }
}

// Main function (menu-driven)
int main() {
    int choice;

    do {
        printf("\n===== Student Record System =====\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Generate Rank List\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                generateRankList();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}