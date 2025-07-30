#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 100

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (strcmp(argv[1], argv[2]) == 0) {
        fprintf(stderr, "Input and output file must differ\n");
        exit(1);
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (!inputFile) {
        fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
        exit(1);
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (!outputFile) {
        fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
        fclose(inputFile);
        exit(1);
    }
char* buffer = NULL; // simulate failure
if (buffer == NULL) {
    fprintf(stderr, "malloc failed\n");
    exit(1);
}

    char **lines = malloc(INITIAL_CAPACITY * sizeof(char *));
    if (!lines) {
        fprintf(stderr, "malloc failed\n");
        fclose(inputFile);
        fclose(outputFile);
        exit(1);
    }

    size_t capacity = INITIAL_CAPACITY;
    size_t count = 0;
    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, inputFile) != -1) {
        if (count == capacity) {
            capacity *= 2;
            char **temp = realloc(lines, capacity * sizeof(char *));
            if (!temp) {
                fprintf(stderr, "malloc failed\n");
                fclose(inputFile);
                fclose(outputFile);
                for (size_t i = 0; i < count; i++) {
                    free(lines[i]);
                }
                free(lines);
                free(line);
                exit(1);
            }
            lines = temp;
        }
        lines[count] = strdup(line);
        if (!lines[count]) {
            fprintf(stderr, "malloc failed\n");
            fclose(inputFile);
            fclose(outputFile);
            for (size_t i = 0; i < count; i++) {
                free(lines[i]);
            }
            free(lines);
            free(line);
            exit(1);
        }
        count++;
    }

    for (ssize_t i = count - 1; i >= 0; i--) {
        fputs(lines[i], outputFile);
        free(lines[i]);
    }

    free(lines);
    free(line);
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}
