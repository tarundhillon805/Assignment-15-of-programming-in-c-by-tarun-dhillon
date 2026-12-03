#include <stdio.h>
#include <string.h>

int main() {
    FILE *in, *out;
    char word[100], search[50], replace[50];

    // Create input.txt
    in = fopen("input.txt", "w");
    fprintf(in, "C is easy and C is useful");
    fclose(in);

    // Open files
    in = fopen("input.txt", "r");
    out = fopen("output.txt", "w");

    if (in == NULL || out == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter word to search: ");
    scanf("%s", search);

    printf("Enter replacement word: ");
    scanf("%s", replace);

    while (fscanf(in, "%s", word) != EOF) {
        if (strcmp(word, search) == 0)
            fprintf(out, "%s ", replace);
        else
            fprintf(out, "%s ", word);
    }

    fclose(in);
    fclose(out);

    printf("Word replaced successfully.");

    return 0;
}