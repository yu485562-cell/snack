#include "score.h"

#include <stdio.h>

int score_load_best(const char *path) {
    int best = 0;
    FILE *file = fopen(path, "r");

    if (file == NULL) {
        return 0;
    }

    if (fscanf(file, "%d", &best) != 1 || best < 0) {
        best = 0;
    }

    fclose(file);
    return best;
}

int score_save_best(const char *path, int score) {
    FILE *file = fopen(path, "w");

    if (file == NULL) {
        return 0;
    }

    fprintf(file, "%d\n", score);
    fclose(file);
    return 1;
}
