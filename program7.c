#include <stdio.h>
#include <ctype.h>

int main() {
    FILE *fp;
    char ch;
    int characters = 0, words = 0, lines = 1;
    int digits = 0, alphabets = 0;
    int spaces = 0, special = 0;
    int inWord = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF) {
        characters++;

        if (isalpha(ch))
            alphabets++;
        else if (isdigit(ch))
            digits++;
        else if (ch == ' ')
            spaces++;
        else if (ch == '\n')
            lines++;
        else
            special++;

        if (ch == ' ' || ch == '\n' || ch == '\t')
            inWord = 0;
        else if (inWord == 0) {
            words++;
            inWord = 1;
        }
    }

    fclose(fp);

    printf("Characters = %d\n", characters);
    printf("Words = %d\n", words);
    printf("Lines = %d\n", lines);
    printf("Digits = %d\n", digits);
    printf("Alphabets = %d\n", alphabets);
    printf("Spaces = %d\n", spaces);
    printf("Special Characters = %d\n", special);

    return 0;
}