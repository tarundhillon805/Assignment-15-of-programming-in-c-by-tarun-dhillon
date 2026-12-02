#include <stdio.h>

int main() {
    FILE *fp;
    char name[50], course[50];
    int roll;
    float m1, m2, m3;

    fp = fopen("notes.txt", "w");

    if (fp == NULL) {
        printf("File cannot be created.");
        return 1;
    }

    printf("Enter student name: ");
    scanf(" %[^\n]", name);

    printf("Enter roll number: ");
    scanf("%d", &roll);

    printf("Enter course name: ");
    scanf(" %[^\n]", course);

    printf("Enter marks in three subjects: ");
    scanf("%f %f %f", &m1, &m2, &m3);

    fprintf(fp, "Student Name: %s\n", name);
    fprintf(fp, "Roll Number: %d\n", roll);
    fprintf(fp, "Course Name: %s\n", course);
    fprintf(fp, "Marks: %.2f %.2f %.2f\n", m1, m2, m3);

    fclose(fp);

    printf("Data written successfully to notes.txt.");

    return 0;
}