#include <stdio.h>

struct Student {
    int id, age;
    char name[50], gender[10];
    float marks, attendance;
};

int main() {
    FILE *fp;
    struct Student s, top;
    int count = 0;
    float totalMarks = 0, totalAttendance = 0;
    float highest = -1, lowest = 101;

    fp = fopen("students.csv", "r");

    if (fp == NULL) {
        printf("Error opening students.csv");
        return 1;
    }

    // Skip header line
    fscanf(fp, "%*[^\n]\n");

    while (fscanf(fp, "%d,%49[^,],%d,%9[^,],%f,%f",
           &s.id, s.name, &s.age, s.gender,
           &s.marks, &s.attendance) == 6) {

        count++;
        totalMarks += s.marks;
        totalAttendance += s.attendance;

        if (s.marks > highest) {
            highest = s.marks;
            top = s;
        }

        if (s.marks < lowest)
            lowest = s.marks;
    }

    fclose(fp);

    if (count == 0) {
        printf("No records found.");
        return 0;
    }

    printf("\nNumber of records = %d\n", count);
    printf("Average marks = %.2f\n", totalMarks / count);
    printf("Highest marks = %.2f\n", highest);
    printf("Lowest marks = %.2f\n", lowest);
    printf("Average attendance = %.2f\n", totalAttendance / count);

    printf("\nStudent with highest marks:\n");
    printf("ID: %d\n", top.id);
    printf("Name: %s\n", top.name);
    printf("Age: %d\n", top.age);
    printf("Gender: %s\n", top.gender);
    printf("Marks: %.2f\n", top.marks);
    printf("Attendance: %.2f\n", top.attendance);

    return 0;
}