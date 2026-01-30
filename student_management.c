#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
    long long id;
    char name[50];
    float cgpa;
};

void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;

    while (1) {
        printf("\n--- Student Management System ---\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

void addStudent() {
    FILE *fp;
    struct student s;

    fp = fopen("students.dat", "ab");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter ID: ");
    scanf("%lld", &s.id);
    getchar();

    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter CGPA: ");
    scanf("%f", &s.cgpa);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student added successfully!\n");
}

void viewStudents() {
    FILE *fp;
    struct student s;

    fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }

    printf("\nID\t\t\tName\t\t\tCGPA\n");
    printf("--------------------------------------------------\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("%lld\t\t%s\t\t%.2f\n", s.id, s.name, s.cgpa);
    }

    fclose(fp);
}

void searchStudent() {
    FILE *fp;
    struct student s;
    long long id;
    int found = 0;

    printf("Enter ID to search: ");
    scanf("%lld", &id);

    fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            printf("ID: %lld\n", s.id);
            printf("Name: %s\n", s.name);
            printf("CGPA: %.2f\n", s.cgpa);
            found = 1;
            break;
        }
    }
    if (!found) printf("Student not found!\n");
    fclose(fp);
}

void updateStudent() {
    FILE *fp;
    struct student s;
    long long id;
    int found = 0;

    printf("Enter ID to update: ");
    scanf("%lld", &id);

    fp = fopen("students.dat", "rb+");
    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            getchar();
            printf("Enter new name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = '\0';

            printf("Enter new CGPA: ");
            scanf("%f", &s.cgpa);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            found = 1;
            break;
        }
    }
    if (found) printf("Student updated successfully!\n");
    else printf("Student not found!\n");
    fclose(fp);
}

void deleteStudent() {
    FILE *fp, *temp;
    struct student s;
    long long id;
    int found = 0;

    printf("Enter ID to delete: ");
    scanf("%lld", &id);

    fp = fopen("students.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File error!\n");
        return;
    }

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id != id) {
            fwrite(&s, sizeof(s), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);
    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) printf("Student deleted successfully!\n");
    else printf("Student not found!\n");
}
