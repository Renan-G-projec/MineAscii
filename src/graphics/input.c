// Ad Maiorem Dei Gloriam!
#include "graphics/input.h"

static struct termios old_term, new_term;
static void init_terminal() {
    tcgetattr(STDIN_FILENO, &new_term);
    tcgetattr(STDIN_FILENO, &old_term);

    new_term.c_lflag &= ~(ECHO | ICANON);

    new_term.c_cc[VMIN] = 0;
    new_term.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_term);
}

static void restore_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &old_term);
}

KeyboardCtx keyboardctx_create(void) {
    init_terminal();
    KeyboardCtx kb;
    kb.pressedKeys[0] = 0;

   
    return kb;
}

void keyboardctx_update(KeyboardCtx *kb) {
    static char bytes[3];
    int bytesRead = read(STDIN_FILENO, bytes, 3);
    
    kb->pressedKeys[0] = 0;
    if (bytesRead) {
        // Handle arrow keys

        if (bytesRead == 3 && bytes[0] == '\033' && bytes[1] == '[') {
            switch (bytes[2]) {
                case 'A':
                    kb->pressedKeys[0] = 'W';
                    break;
                case 'B':
                    kb->pressedKeys[0] = 'S';
                    break;
                case 'C':
                    kb->pressedKeys[0] = 'D';
                    break;
                case 'D':
                    kb->pressedKeys[0] = 'A';
                    break;
            }
        } else {
            kb->pressedKeys[0] = bytes[0];
        }
    }
    return;
}

inline void keyboardctx_destroy(KeyboardCtx* kb) {
    restore_terminal();
}

inline void keyboardctx_bindwindowctx(KeyboardCtx* kb, GLFWwindow *win) {
    return;
}

uint8_t keyboardctx_isKeyPressed(KeyboardCtx *kb, unsigned char key) {
    return kb->pressedKeys[0] == key || toupper(kb->pressedKeys[0]) == key;
}