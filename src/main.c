// Ad Maiorem Dei Gloriam!
#include <sys/ioctl.h>
#include "engine.h"

static bool checkTerminalSize() {
    struct winsize ws;
    ioctl(STDIN_FILENO, TIOCGWINSZ, &ws);

    return ws.ws_col >= WINDOW_MODE_WIDTH && ws.ws_row >= WINDOW_MODE_HEIGHT;
}

int main(void) {
    if (!checkTerminalSize()) {
        puts("Error: Could not start the game because the terminal is so small.\nScale it up to make the game run correctly.");
        return 1;
    }

    Engine engine;
    if (engine_init(&engine) != 0) {
        puts("Error: Could not start the engine. Exiting...\n");
        return 1;
    }

    engine_start_gameloop(&engine);
    engine_destroy(&engine);
    return 0;
}