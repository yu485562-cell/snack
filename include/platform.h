#ifndef PLATFORM_H
#define PLATFORM_H

typedef enum {
    KEY_NONE,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_PAUSE,
    KEY_RESTART,
    KEY_QUIT
} InputKey;

int platform_init(void);
void platform_cleanup(void);
InputKey platform_read_key(void);
void platform_clear_screen(void);
void platform_move_cursor_home(void);
void platform_sleep_ms(int milliseconds);
void platform_hide_cursor(void);
void platform_show_cursor(void);

#endif
