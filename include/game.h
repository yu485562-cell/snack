#ifndef GAME_H
#define GAME_H

#include "snake.h"

#define BOARD_WIDTH 40
#define BOARD_HEIGHT 20
#define SCORE_PATH "data/scores.txt"

typedef struct {
    Snake snake;
    Position food;
    int score;
    int best_score;
    int frame_delay_ms;
    int running;
    int paused;
    int game_over;
    int save_failed;
} Game;

int game_run(void);

#endif
