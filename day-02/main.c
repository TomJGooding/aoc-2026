#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Missing input file argument\n");
        return EXIT_FAILURE;
    }

    const char *input_path = argv[1];
    FILE *f = fopen(input_path, "r");
    if (!f) {
        fprintf(stderr, "Cannot open %s\n", input_path);
        return EXIT_FAILURE;
    }

    size_t distance = 0;
    // roygbv...
    char c = 'r';
    size_t c_idx = 0;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') break;
        switch (c) {
            case 'r': c_idx = 0; break;
            case 'o': c_idx = 1; break;
            case 'y': c_idx = 2; break;
            case 'g': c_idx = 3; break;
            case 'b': c_idx = 4; break;
            case 'v': c_idx = 5; break;
        }
        size_t r_idx = distance % 6;
        if (r_idx < c_idx) {
            distance += c_idx - r_idx;
        } else  {
            distance += 6 - (r_idx - c_idx);
        }
    }
    fclose(f);

    printf("--- Day 2: Fulminating Farmland ---\n");
    printf("Answer for part 1: %zu\n", distance);
}
