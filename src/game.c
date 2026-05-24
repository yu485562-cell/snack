#include "game.h"
#include "platform.h"
#include "score.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void game_reset(Game *game);
static void game_place_food(Game *game);
static void game_handle_input(Game *game, InputKey key);
static void game_update(Game *game);
static void game_render(const Game *game);
static int game_hits_wall(Position pos);
static int game_delay_for_score(int score);

int game_run(void) {
    Game game;

    srand((unsigned int)time(NULL));
    platform_hide_cursor();
    platform_clear_screen();

    game.best_score = score_load_best(SCORE_PATH);
    game.save_failed = 0;
    game_reset(&game);

    while (game.running) {
        InputKey key = platform_read_key();
        game_handle_input(&game, key);

        if (!game.paused && !game.game_over) {
            game_update(&game);
        }

        game_render(&game);
        platform_sleep_ms(game.frame_delay_ms);
    }

    platform_clear_screen();
    platform_show_cursor();

    if (game.save_failed) {
        printf("提示：最高分保存失败，请检查 data 目录是否存在。\n");
    }

    printf("游戏结束，最终得分：%d，最高分：%d\n", game.score, game.best_score);
    return 0;
}

static void game_reset(Game *game) {
    snake_init(&game->snake, BOARD_WIDTH / 2, BOARD_HEIGHT / 2);
    game->score = 0;
    game->frame_delay_ms = 130;
    game->running = 1;
    game->paused = 0;
    game->game_over = 0;
    game_place_food(game);
}

static void game_place_food(Game *game) {
    Position food;

    do {
        food.x = rand() % BOARD_WIDTH;
        food.y = rand() % BOARD_HEIGHT;
    } while (snake_contains(&game->snake, food, 1));

    game->food = food;
}

static void game_handle_input(Game *game, InputKey key) {
    if (key == KEY_NONE) {
        return;
    }

    if (key == KEY_QUIT) {
        game->running = 0;
        return;
    }

    if (key == KEY_PAUSE && !game->game_over) {
        game->paused = !game->paused;
        return;
    }

    if (key == KEY_RESTART && game->game_over) {
        int best = game->best_score;
        int save_failed = game->save_failed;
        game_reset(game);
        game->best_score = best;
        game->save_failed = save_failed;
        return;
    }

    if (game->paused || game->game_over) {
        return;
    }

    if (key == KEY_UP) {
        snake_change_direction(&game->snake, DIR_UP);
    } else if (key == KEY_DOWN) {
        snake_change_direction(&game->snake, DIR_DOWN);
    } else if (key == KEY_LEFT) {
        snake_change_direction(&game->snake, DIR_LEFT);
    } else if (key == KEY_RIGHT) {
        snake_change_direction(&game->snake, DIR_RIGHT);
    }
}

static void game_update(Game *game) {
    Position next = snake_next_head(&game->snake);
    int grow = position_equal(next, game->food);

    if (game_hits_wall(next) || snake_contains(&game->snake, next, 0)) {
        game->game_over = 1;

        if (game->score > game->best_score) {
            game->best_score = game->score;
            if (!score_save_best(SCORE_PATH, game->best_score)) {
                game->save_failed = 1;
            }
        }

        return;
    }

    snake_move(&game->snake, next, grow);

    if (grow) {
        game->score += 10;
        game->frame_delay_ms = game_delay_for_score(game->score);
        game_place_food(game);
    }
}

static void game_render(const Game *game) {
    platform_move_cursor_home();

    printf("C语言终端贪吃蛇 | 得分: %d | 最高分: %d | 长度: %d\n",
           game->score,
           game->best_score,
           game->snake.length);
    printf("控制: W/A/S/D 或方向键移动，P 暂停，R 重新开始，Q 退出\n\n");

    for (int x = 0; x < BOARD_WIDTH + 2; ++x) {
        putchar('#');
    }
    putchar('\n');

    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        putchar('#');
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            Position pos = {x, y};

            if (position_equal(game->snake.body[0], pos)) {
                putchar('O');
            } else if (snake_contains(&game->snake, pos, 0)) {
                putchar('o');
            } else if (position_equal(game->food, pos)) {
                putchar('*');
            } else {
                putchar(' ');
            }
        }
        putchar('#');
        putchar('\n');
    }

    for (int x = 0; x < BOARD_WIDTH + 2; ++x) {
        putchar('#');
    }
    putchar('\n');

    if (game->paused) {
        printf("\n游戏已暂停，按 P 继续。\n");
    }

    if (game->game_over) {
        printf("\n游戏结束！按 R 重新开始，按 Q 退出。\n");
    }

    fflush(stdout);
}

static int game_hits_wall(Position pos) {
    return pos.x < 0 || pos.x >= BOARD_WIDTH || pos.y < 0 || pos.y >= BOARD_HEIGHT;
}

static int game_delay_for_score(int score) {
    int delay = 130 - (score / 50) * 10;
    return delay < 60 ? 60 : delay;
}
