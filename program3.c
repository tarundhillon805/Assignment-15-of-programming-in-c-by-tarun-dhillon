#include <stdio.h>

int main() {
    FILE *source, *destination;
    char ch;
    int count = 0;

    source = fopen("notes.txt", "r");
    destination = fopen("destination.txt", "w");

    if (source == NULL || destination == NULL) {
        printf("Error opening file.");
        return 1;
    }

    while ((ch = fgetc(source)) != EOF) {
        fputc(ch, destination);
        count++;
    }

    fclose(source);
    fclose(destination);

    printf("File copied successfully.\n");
    printf("Total characters copied = %d", count);

    return 0;
}