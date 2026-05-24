#include "game.h"
#include "platform.h"

#include <stdio.h>

int main(void) {
    if (!platform_init()) {
        fprintf(stderr, "终端初始化失败，程序退出。\n");
        return 1;
    }

    int result = game_run();
    platform_cleanup();
    return result;
}
