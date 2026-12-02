#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_IDS 1000

typedef struct {
    int id;
    size_t count;
} IdCount;

int compare_id_counts(const void *a, const void *b) {
    IdCount id_a = *(const IdCount*)a;
    IdCount id_b = *(const IdCount*)b;

    if (id_a.count < id_b.count) return 1;
    if (id_a.count > id_b.count) return -1;
    return 0;
}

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

    // TODO: This would be so much easier with a proper hash table!
    IdCount id_counts[MAX_IDS];
    for (size_t i = 0; i < MAX_IDS; ++i) {
        id_counts[i].id = i;
        id_counts[i].count = 0;
    }

    char line[5];
    while (fgets(line, sizeof(line), f)) {
        int i = atoi(line);
        id_counts[i].count++;
    }

    fclose(f);

    qsort(id_counts, MAX_IDS, sizeof(IdCount), compare_id_counts);

    int part_one = id_counts[0].id * id_counts[1].id * id_counts[2].id;

    // TODO: Yup, this definitely needs a proper hash table!!!
    int part_two = 1;
    size_t bottom_count = 0;
    for (size_t i = MAX_IDS - 1; i >= 1; --i) {
        if (id_counts[i].count > 0) {
            part_two *= id_counts[i].id;
            bottom_count++;
        }
        if (bottom_count >= 3) {
            break;
        }
    }

    printf("--- Day 1: Dusty Shed ---\n");
    printf("Answer for part 1: %d\n", part_one);
    printf("Answer for part 2: %d\n", part_two);
}
