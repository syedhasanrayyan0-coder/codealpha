#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float gpa;
    char course[30];
} Student;

void add_student();
void delete_student();
void update_student();
void search_student();
void display_all();

int main() {
    int choice;

    while (1) {
        printf("\n--- STUDENT RECORD MANAGEMENT ---\n");
        printf("1. Add Student\n2. Delete Student\n3. Update Student\n");
        printf("4. Search Student\n5. Display All\n6. Exit\n");
        printf("Select Option: ");
        
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: add_student(); break;
            case 2: delete_student(); break;
            case 3: update_student(); break;
            case 4: search_student(); break;
            case 5: display_all(); break;
            case 6: exit(0);
            default: printf("Invalid choice.\n");
        }
    }
    return 0;
}

void add_student() {
    Student s;
    FILE *f = fopen("students.dat", "ab");
    if (!f) return;

    printf("Enter ID: ");
    scanf("%d", &s.id);
    printf("Enter Name: ");
    scanf(" %[^\n]s", s.name);
    printf("Enter Course: ");
    scanf(" %[^\n]s", s.course);
    printf("Enter GPA: ");
    scanf("%f", &s.gpa);

    fwrite(&s, sizeof(Student), 1, f);
    fclose(f);
    printf("Record added.\n");
}

void search_student() {
    int id, found = 0;
    Student s;
    FILE *f = fopen("students.dat", "rb");
    if (!f) return;

    printf("Enter ID to search: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(Student), 1, f)) {
        if (s.id == id) {
            printf("\nFound: %s | Course: %s | GPA: %.2f\n", s.name, s.course, s.gpa);
            found = 1;
            break;
        }
    }
    if (!found) printf("Student not found.\n");
    fclose(f);
}

void update_student() {
    int id, found = 0;
    Student s;
    FILE *f = fopen("students.dat", "rb+");
    if (!f) return;

    printf("Enter ID to update: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(Student), 1, f)) {
        if (s.id == id) {
            printf("New Name: ");
            scanf(" %[^\n]s", s.name);
            printf("New GPA: ");
            scanf("%f", &s.gpa);

            fseek(f, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, f);
            printf("Record updated.\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("Not found.\n");
    fclose(f);
}

void delete_student() {
    int id, found = 0;
    Student s;
    FILE *f = fopen("students.dat", "rb");
    FILE *t = fopen("temp.dat", "wb");

    if (!f || !t) return;

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(Student), 1, f)) {
        if (s.id == id) {
            found = 1;
        } else {
            fwrite(&s, sizeof(Student), 1, t);
        }
    }

    fclose(f);
    fclose(t);
    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) printf("Record deleted.\n");
    else printf("Not found.\n");
}

void display_all() {
    Student s;
    FILE *f = fopen("students.dat", "rb");
    if (!f) return;

    printf("\nID\tNAME\t\tCOURSE\t\tGPA\n");
    printf("-------------------------------------------\n");
    while (fread(&s, sizeof(Student), 1, f)) {
        printf("%d\t%-15s\t%-10s\t%.2f\n", s.id, s.name, s.course, s.gpa);
    }
    fclose(f);
}