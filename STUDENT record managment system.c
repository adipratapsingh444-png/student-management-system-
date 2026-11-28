#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    char course[30];
    float marks;
};

void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

const char *FILE_NAME = "students.dat";

int main() {
    int choice;

    while (1) {
        printf("\n=== Student Record Management System ===\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student Marks\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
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
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter 1-6.\n");
        }
    }
    return 0;
}

void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Student s;
    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    getchar(); // clear newline from buffer

    printf("Enter Student Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; // remove trailing newline

    printf("Enter Course (e.g., BCA): ");
    fgets(s.course, sizeof(s.course), stdin);
    s.course[strcspn(s.course, "\n")] = 0;

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);
    printf("Student record added successfully!\n");
}

void viewStudents() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found. Add a student first.\n");
        return;
    }

    struct Student s;
    int count = 0;
    printf("\n%-10s %-25s %-15s %-10s\n", "ID", "Name", "Course", "Marks");
    printf("---------------------------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        printf("%-10d %-25s %-15s %-10.2f\n", s.id, s.name, s.course, s.marks);
        count++;
    }

    if (count == 0) {
        printf("No records available.\n");
    }
    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    int searchId, found = 0;
    struct Student s;
    printf("Enter Student ID to search: ");
    scanf("%d", &searchId);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.id == searchId) {
            printf("\nRecord Found:\n");
            printf("ID: %d | Name: %s | Course: %s | Marks: %.2f\n", s.id, s.name, s.course, s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with ID %d not found.\n", searchId);
    }
    fclose(fp);
}

void updateStudent() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    int updateId, found = 0;
    struct Student s;
    printf("Enter Student ID to update marks: ");
    scanf("%d", &updateId);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.id == updateId) {
            printf("Current Marks for %s: %.2f\n", s.name, s.marks);
            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -(long)sizeof(struct Student), SEEK_CUR);
            fwrite(&s, sizeof(struct Student), 1, fp);
            printf("Marks updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with ID %d not found.\n", updateId);
    }
    fclose(fp);
}

void deleteStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    int deleteId, found = 0;
    struct Student s;
    printf("Enter Student ID to delete: ");
    scanf("%d", &deleteId);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.id == deleteId) {
            found = 1;
        } else {
            fwrite(&s, sizeof(struct Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) {
        printf("Student record deleted successfully!\n");
    } else {
        printf("Student with ID %d not found.\n", deleteId);
    }
}