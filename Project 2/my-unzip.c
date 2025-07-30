#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");
        if (!file) {
            printf("my-unzip: cannot open file\n");
            return 1;
        }

        int count;
        char ch;

        while (fread(&count, sizeof(int), 1, file)) {
            if (fread(&ch, sizeof(char), 1, file)) {
                for (int j = 0; j < count; j++) {
                    putchar(ch);
                }
            }
        }

        fclose(file);
    }

    return 0;
}
