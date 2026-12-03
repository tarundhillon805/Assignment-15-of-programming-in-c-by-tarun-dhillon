#include <stdio.h>

int main() {
    FILE *fp;
    int roll, marks;
    char name[50];
    char ch;

    fp = fopen("students.txt", "a");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    printf("Enter name: ");
    scanf(" %[^\n]", name);

    printf("Enter marks: ");
    scanf("%d", &marks);

    fprintf(fp, "%d %s %d\n", roll, name, marks);

    fclose(fp);

    printf("\nComplete contents of file:\n");

    fp = fopen("students.txt", "r");

    while ((ch = fgetc(fp)) != EOF) {
        printf("%c", ch);
    }

    fclose(fp);

    return 0;
}