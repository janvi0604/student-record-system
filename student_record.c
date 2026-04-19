#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "students.dat"

struct Student {
    int rollNo;
    char name[50];
    float marks;
    char grade;
};

char calculateGrade(float marks) {
    if (marks >= 90) return 'A';
    else if (marks >= 75) return 'B';
    else if (marks >= 60) return 'C';
    else if (marks >= 40) return 'D';
    else return 'F';
}

void addStudent() {
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "ab");
    if (!fp) { printf("Error opening file!\n"); return; }

    printf("\nEnter Roll No: ");
    scanf("%d", &s.rollNo);
    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter Marks (out of 100): ");
    scanf("%f", &s.marks);
    s.grade = calculateGrade(s.marks);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("Student added successfully!\n");
}

void displayAll() {
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) { printf("No records found!\n"); return; }

    printf("\n%-10s %-25s %-10s %-5s\n", "Roll No", "Name", "Marks", "Grade");
    printf("------------------------------------------------------------\n");
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("%-10d %-25s %-10.2f %-5c\n", s.rollNo, s.name, s.marks, s.grade);
    }
    fclose(fp);
}

void searchStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) { printf("No records found!\n"); return; }

    printf("\nEnter Roll No to search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollNo == roll) {
            printf("\nRoll No: %d\nName: %s\nMarks: %.2f\nGrade: %c\n",
                   s.rollNo, s.name, s.marks, s.grade);
            found = 1;
            break;
        }
    }
    if (!found) printf("Student not found!\n");
    fclose(fp);
}

void deleteStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp) { printf("No records found!\n"); return; }

    printf("\nEnter Roll No to delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.rollNo == roll) { found = 1; continue; }
        fwrite(&s, sizeof(s), 1, temp);
    }
    fclose(fp);
    fclose(temp);
    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) printf("Student deleted successfully!\n");
    else printf("Student not found!\n");
}

int main() {
    int choice;
    printf("=================================\n");
    printf("   Student Record System in C   \n");
    printf("=================================\n");

    while (1) {
        printf("\n1. Add Student\n2. Display All\n3. Search Student\n4. Delete Student\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: printf("Goodbye!\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}