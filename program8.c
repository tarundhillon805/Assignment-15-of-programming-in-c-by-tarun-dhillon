#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    FILE *fp;
    struct Student s;
    int i;

    fp = fopen("students.dat", "wb");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter details of 5 students:\n");

    for (i = 0; i < 5; i++) {
        printf("\nStudent %d\n", i + 1);

        printf("Enter roll number: ");
        scanf("%d", &s.roll);

        printf("Enter name: ");
        scanf(" %[^\n]", s.name);

        printf("Enter marks: ");
        scanf("%f", &s.marks);

        fwrite(&s, sizeof(s), 1, fp);
    }

    fclose(fp);

    fp = fopen("students.dat", "rb");

    printf("\nStudent Records:\n");

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        printf("\nRoll Number: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f\n", s.marks);
    }

    fclose(fp);

    return 0;
}