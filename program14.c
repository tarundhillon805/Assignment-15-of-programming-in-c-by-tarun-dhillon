#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student {
    int id, age;
    char name[50], gender[10];
    float marks, attendance;
    int missingMarks;
};

int main() {
    FILE *fp, *out, *report;
    struct Student s[100];
    char line[200], marksText[20];
    int n = 0, i, j;
    int original = 0, duplicate = 0, invalid = 0, corrected = 0;
    float sum = 0, average;
    int validMarks = 0;

    fp = fopen("students.csv", "r");

    if (fp == NULL) {
        printf("Error opening students.csv");
        return 1;
    }

    // Skip header
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {

        // Remove blank lines
        if (line[0] == '\n')
            continue;

        original++;

        if (sscanf(line, "%d,%49[^,],%d,%9[^,],%19[^,],%f",
            &s[n].id, s[n].name, &s[n].age,
            s[n].gender, marksText, &s[n].attendance) < 5)
            continue;


        int isDuplicate = 0;

        for (j = 0; j < n; j++) {
            if (s[j].id == s[n].id) {
                isDuplicate = 1;
                duplicate++;
                break;
            }
        }

        if (isDuplicate)
            continue;

        // Check missing marks
        if (strlen(marksText) == 0) {
            s[n].missingMarks = 1;
            s[n].marks = 0;
        } else {
            s[n].missingMarks = 0;
            s[n].marks = atof(marksText);

            if (s[n].marks >= 0 && s[n].marks <= 100) {
                sum += s[n].marks;
                validMarks++;
            }
        }

        // Check invalid data
        if ((!s[n].missingMarks &&
             (s[n].marks < 0 || s[n].marks > 100)) ||
             s[n].attendance < 0 ||
             s[n].attendance > 100) {

            invalid++;
            continue;
        }

        n++;
    }

    fclose(fp);

    // Calculate average marks
    if (validMarks > 0)
        average = sum / validMarks;
    else
        average = 0;

    // Replace missing marks
    for (i = 0; i < n; i++) {
        if (s[i].missingMarks) {
            s[i].marks = average;
            corrected++;
        }
    }

    // Create cleaned CSV
    out = fopen("cleaned_students.csv", "w");

    fprintf(out, "ID,Name,Age,Gender,Marks,Attendance\n");

    for (i = 0; i < n; i++) {
        fprintf(out, "%d,%s,%d,%s,%.2f,%.2f\n",
                s[i].id, s[i].name, s[i].age,
                s[i].gender, s[i].marks,
                s[i].attendance);
    }

    fclose(out);

    // Create report
    report = fopen("report.txt", "w");

    fprintf(report, "Original Records: %d\n", original);
    fprintf(report, "Duplicate Records: %d\n", duplicate);
    fprintf(report, "Invalid Records: %d\n", invalid);
    fprintf(report, "Corrected Records: %d\n", corrected);
    fprintf(report, "Final Records: %d\n", n);

    fclose(report);

    printf("Dataset cleaned successfully.\n");
    printf("Cleaned data: cleaned_students.csv\n");
    printf("Report: report.txt\n");

    return 0;
}