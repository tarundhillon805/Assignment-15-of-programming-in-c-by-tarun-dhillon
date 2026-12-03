#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    FILE *fp;
    struct Student s;
    int roll, found = 0;
    float newMarks;

    fp = fopen("students.dat", "rb+");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1) {

        if (s.roll == roll) {
            printf("Enter new marks: ");
            scanf("%f", &newMarks);

            s.marks = newMarks;

            fseek(fp, sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            printf("Record updated successfully.");
            break;
        }
    }

    if (found == 0)
        printf("Student not found.");

    fclose(fp);

    return 0;
}