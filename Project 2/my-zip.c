#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");
        if (!file) {
            printf("my-zip: cannot open file\n");
            return 1;
        }

        int current = fgetc(file);
        if (current == EOF) {
            fclose(file);
            continue;
        }

        int count = 1;
        int next;

        while ((next = fgetc(file)) != EOF) {
            if (next == current) {
                count++;
            } else {
                fwrite(&count, sizeof(int), 1, stdout);
                fputc(current, stdout);
                current = next;
                count = 1;
            }
        }

        fwrite(&count, sizeof(int), 1, stdout);
        fputc(current, stdout);
        fclose(file);
    }

    return 0;
}
