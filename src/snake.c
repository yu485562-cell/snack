#include "snake.h"

void snake_init(Snake *snake, int start_x, int start_y) {
    snake->length = 3;
    snake->direction = DIR_RIGHT;
    snake->body[0] = (Position){start_x, start_y};
    snake->body[1] = (Position){start_x - 1, start_y};
    snake->body[2] = (Position){start_x - 2, start_y};
}

Position snake_next_head(const Snake *snake) {
    Position next = snake->body[0];

    if (snake->direction == DIR_UP) {
        next.y--;
    } else if (snake->direction == DIR_DOWN) {
        next.y++;
    } else if (snake->direction == DIR_LEFT) {
        next.x--;
    } else if (snake->direction == DIR_RIGHT) {
        next.x++;
    }

    return next;
}

int snake_change_direction(Snake *snake, Direction next) {
    Direction current = snake->direction;

    /* 禁止直接反向移动，避免蛇头瞬间撞到自己的第二节身体。 */
    if ((current == DIR_UP && next == DIR_DOWN) ||
        (current == DIR_DOWN && next == DIR_UP) ||
        (current == DIR_LEFT && next == DIR_RIGHT) ||
        (current == DIR_RIGHT && next == DIR_LEFT)) {
        return 0;
    }

    snake->direction = next;
    return 1;
}

void snake_move(Snake *snake, Position next_head, int grow) {
    int new_length = snake->length;

    if (grow && new_length < MAX_SNAKE_LENGTH) {
        new_length++;
    }

    for (int i = new_length - 1; i > 0; --i) {
        snake->body[i] = snake->body[i - 1];
    }

    snake->body[0] = next_head;
    snake->length = new_length;
}

int snake_contains(const Snake *snake, Position pos, int include_head) {
    int start = include_head ? 0 : 1;

    for (int i = start; i < snake->length; ++i) {
        if (position_equal(snake->body[i], pos)) {
            return 1;
        }
    }

    return 0;
}

int position_equal(Position a, Position b) {
    return a.x == b.x && a.y == b.y;
}
