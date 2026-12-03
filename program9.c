#include <stdio.h>

struct Employee {
    int id;
    char name[30];
    char department[30];
    float salary;
};

int main() {
    FILE *fp;
    struct Employee e;

    fp = fopen("employees.dat", "ab");

    if (fp == NULL) {
        printf("Error opening file");
        return 1;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &e.id);

    printf("Enter Name: ");
    scanf("%s", e.name);

    printf("Enter Department: ");
    scanf("%s", e.department);

    printf("Enter Salary: ");
    scanf("%f", &e.salary);

    fwrite(&e, sizeof(struct Employee), 1, fp);

    fclose(fp);

    printf("Employee record added successfully.");

    return 0;
}