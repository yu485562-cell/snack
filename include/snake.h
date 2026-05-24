#ifndef SNAKE_H
#define SNAKE_H

#define MAX_SNAKE_LENGTH 800

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct {
    Position body[MAX_SNAKE_LENGTH];
    int length;
    Direction direction;
} Snake;

void snake_init(Snake *snake, int start_x, int start_y);
Position snake_next_head(const Snake *snake);
int snake_change_direction(Snake *snake, Direction next);
void snake_move(Snake *snake, Position next_head, int grow);
int snake_contains(const Snake *snake, Position pos, int include_head);
int position_equal(Position a, Position b);

#endif
