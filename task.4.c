
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"
#define TEMP_FILE "temp.dat"

// Structure for student records
struct Student
{
    int id;
    char name[50];
    char course[50];
    float marks;
};

// Function to add a student
void addStudent()
{
    struct Student s, temp;
    int found = 0;

    FILE *fp = fopen(FILE_NAME, "ab+");

    if (fp == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    printf("Enter Student ID: ");
    if (scanf("%d", &s.id) != 1)
    {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    // Check for duplicate ID
    rewind(fp);
    while (fread(&temp, sizeof(temp), 1, fp) == 1)
    {
        if (temp.id == s.id)
        {
            found = 1;
            break;
        }
    }

    if (found)
    {
        printf("Student ID already exists!\n");
        fclose(fp);
        return;
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Course: ");
    scanf(" %49[^\n]", s.course);

    printf("Enter Marks: ");
    if (scanf("%f", &s.marks) != 1)
    {
        printf("Invalid marks!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    if (s.marks < 0 || s.marks > 100)
    {
        printf("Marks must be between 0 and 100!\n");
        fclose(fp);
        return;
    }

    fseek(fp, 0, SEEK_END);

    if (fwrite(&s, sizeof(s), 1, fp) == 1)
        printf("Student added successfully!\n");
    else
        printf("Error saving student!\n");

    fclose(fp);
}

// Function to display all students
void listStudents()
{
    struct Student s;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("\n----- STUDENT RECORDS -----\n");

    int count = 0;

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("\nID: %d\n", s.id);
        printf("Name: %s\n", s.name);
        printf("Course: %s\n", s.course);
        printf("Marks: %.2f\n", s.marks);
        count++;
    }

    if (count == 0)
        printf("No records available!\n");

    fclose(fp);
}

// Function to search for a student
void searchStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Student ID to search: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.id == id)
        {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Course: %s\n", s.course);
            printf("Marks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

// Function to delete a student
void deleteStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    FILE *temp = fopen(TEMP_FILE, "wb");

    if (temp == NULL)
    {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    printf("Enter Student ID to delete: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        fclose(fp);
        fclose(temp);
        remove(TEMP_FILE);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.id == id)
        {
            found = 1;
        }
        else
        {
            if (fwrite(&s, sizeof(s), 1, temp) != 1)
            {
                printf("Error writing temporary file!\n");
                fclose(fp);
                fclose(temp);
                remove(TEMP_FILE);
                return;
            }
        }
    }

    if (ferror(fp))
    {
        printf("Error reading records!\n");
        fclose(fp);
        fclose(temp);
        remove(TEMP_FILE);
        return;
    }

    fclose(fp);

    if (fclose(temp) != 0)
    {
        printf("Error closing temporary file!\n");
        remove(TEMP_FILE);
        return;
    }

    if (!found)
    {
        printf("Student not found!\n");
        remove(TEMP_FILE);
        return;
    }

    // Replace the old file with the updated file
    if (remove(FILE_NAME) != 0)
    {
        printf("Unable to replace the records file!\n");
        remove(TEMP_FILE);
        return;
    }

    if (rename(TEMP_FILE, FILE_NAME) != 0)
    {
        printf("Unable to rename temporary file!\n");
        return;
    }

    printf("Student deleted successfully!\n");
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== STUDENT RECORD SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. List Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Exiting.\n");
            break;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                listStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                printf("Thank you for using the system!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
