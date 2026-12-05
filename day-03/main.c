#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    char grid[256][256];
    size_t rows = 0;
    while (fgets(grid[rows], sizeof(grid[rows]), f)) {
        ++rows;
    }

    size_t squares = 0;

    for (size_t y = 0; y < rows; ++y) {
        for (char *p1 = grid[y]; (p1 = strchr(p1, '#')); ++p1) {
            size_t x1 = (size_t)(p1 - grid[y]);
            for (char *p2 = p1 + 1; (p2 = strchr(p2, '#')); ++p2) {
                size_t x2 = (size_t)(p2 - grid[y]);
                size_t dx = x2 - x1;
                if (y + dx < rows) {
                    if (grid[y + dx][x1] == '#' && grid[y + dx][x2] == '#') {
                        squares++;
                    }
                }
            }
        }
    }

    printf("--- Day 3: Foggy Forest ---\n");
    printf("Answer for part 1: %zu\n", squares);
}
