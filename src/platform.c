#include "platform.h"

#include <stdio.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>

int platform_init(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    return 1;
}

void platform_cleanup(void) {
    platform_show_cursor();
}

InputKey platform_read_key(void) {
    if (!_kbhit()) {
        return KEY_NONE;
    }

    int ch = _getch();

    if (ch == 0 || ch == 224) {
        int arrow = _getch();
        if (arrow == 72) return KEY_UP;
        if (arrow == 80) return KEY_DOWN;
        if (arrow == 75) return KEY_LEFT;
        if (arrow == 77) return KEY_RIGHT;
        return KEY_NONE;
    }

    if (ch == 'w' || ch == 'W') return KEY_UP;
    if (ch == 's' || ch == 'S') return KEY_DOWN;
    if (ch == 'a' || ch == 'A') return KEY_LEFT;
    if (ch == 'd' || ch == 'D') return KEY_RIGHT;
    if (ch == 'p' || ch == 'P') return KEY_PAUSE;
    if (ch == 'r' || ch == 'R') return KEY_RESTART;
    if (ch == 'q' || ch == 'Q') return KEY_QUIT;

    return KEY_NONE;
}

void platform_clear_screen(void) {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD home = {0, 0};
    DWORD written = 0;
    CONSOLE_SCREEN_BUFFER_INFO info;
    DWORD cells = 0;

    if (output == INVALID_HANDLE_VALUE ||
        !GetConsoleScreenBufferInfo(output, &info)) {
        return;
    }

    cells = (DWORD)(info.dwSize.X * info.dwSize.Y);
    FillConsoleOutputCharacter(output, ' ', cells, home, &written);
    FillConsoleOutputAttribute(output, info.wAttributes, cells, home, &written);
    SetConsoleCursorPosition(output, home);
}

void platform_move_cursor_home(void) {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD home = {0, 0};

    if (output == INVALID_HANDLE_VALUE) {
        return;
    }

    SetConsoleCursorPosition(output, home);
}

void platform_sleep_ms(int milliseconds) {
    Sleep((DWORD)milliseconds);
}

void platform_hide_cursor(void) {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;

    if (output == INVALID_HANDLE_VALUE) {
        return;
    }

    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(output, &info);
}

void platform_show_cursor(void) {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;

    if (output == INVALID_HANDLE_VALUE) {
        return;
    }

    info.dwSize = 100;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(output, &info);
}

#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

static struct termios original_termios;
static int terminal_ready = 0;

int platform_init(void) {
    struct termios raw;

    if (tcgetattr(STDIN_FILENO, &original_termios) == -1) {
        return 0;
    }

    raw = original_termios;
    raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) {
        return 0;
    }

    terminal_ready = 1;
    return 1;
}

void platform_cleanup(void) {
    if (terminal_ready) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
    }
    platform_show_cursor();
}

InputKey platform_read_key(void) {
    unsigned char ch;
    fd_set set;
    struct timeval timeout;

    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;

    if (select(STDIN_FILENO + 1, &set, NULL, NULL, &timeout) <= 0) {
        return KEY_NONE;
    }

    if (read(STDIN_FILENO, &ch, 1) != 1) {
        return KEY_NONE;
    }

    if (ch == '\033') {
        unsigned char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) != 1) return KEY_NONE;
        if (read(STDIN_FILENO, &seq[1], 1) != 1) return KEY_NONE;
        if (seq[0] == '[' && seq[1] == 'A') return KEY_UP;
        if (seq[0] == '[' && seq[1] == 'B') return KEY_DOWN;
        if (seq[0] == '[' && seq[1] == 'C') return KEY_RIGHT;
        if (seq[0] == '[' && seq[1] == 'D') return KEY_LEFT;
        return KEY_NONE;
    }

    if (ch == 'w' || ch == 'W') return KEY_UP;
    if (ch == 's' || ch == 'S') return KEY_DOWN;
    if (ch == 'a' || ch == 'A') return KEY_LEFT;
    if (ch == 'd' || ch == 'D') return KEY_RIGHT;
    if (ch == 'p' || ch == 'P') return KEY_PAUSE;
    if (ch == 'r' || ch == 'R') return KEY_RESTART;
    if (ch == 'q' || ch == 'Q') return KEY_QUIT;

    return KEY_NONE;
}

void platform_clear_screen(void) {
    printf("\033[2J\033[H");
}

void platform_move_cursor_home(void) {
    printf("\033[H");
}

void platform_sleep_ms(int milliseconds) {
    usleep((useconds_t)milliseconds * 1000);
}

void platform_hide_cursor(void) {
    printf("\033[?25l");
}

void platform_show_cursor(void) {
    printf("\033[?25h");
}
#endif
