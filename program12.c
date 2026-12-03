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

    // Create sample student records
    fp = fopen("students.dat", "wb");

    struct Student list[3] = {
        {1, "Tarun", 75},
        {2, "Rahul", 80},
        {3, "Aman", 85}
    };

    fwrite(list, sizeof(struct Student), 3, fp);
    fclose(fp);

    // Open file for updating
    fp = fopen("students.dat", "rb+");

    printf("Enter roll number to update (1-3): ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1) {

        if (s.roll == roll) {

            printf("Student: %s\n", s.name);
            printf("Current Marks: %.2f\n", s.marks);

            printf("Enter new marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -(long)sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("Record updated successfully.");
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Student not found.");

    fclose(fp);

    return 0;
}