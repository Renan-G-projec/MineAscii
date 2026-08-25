// Ad Maiorem Dei Gloriam!
#include "graphics/formatter.h"

Formatter formatter_init(void) {
    Formatter formatter;
    formatter.pixels = malloc(WINDOW_MODE_WIDTH * WINDOW_MODE_HEIGHT  * 3);
    return formatter;
}

void formatter_get_pixels(Formatter *formatter) {
    glReadPixels(0, 0, WINDOW_MODE_WIDTH, WINDOW_MODE_HEIGHT, GL_RGB, GL_UNSIGNED_BYTE, formatter->pixels);
    // OpenGL reads the pixel from bottom left corner. SO we need to invert the pixels order
    for (int i = 0; i < WINDOW_MODE_HEIGHT / 2; ++i) {
        static uint8_t swap_buffer[WINDOW_MODE_WIDTH * 3];

        int pixelsPointerOffset = i * 3 * WINDOW_MODE_WIDTH;
        int pixelsReverseLinePointerOffset = (WINDOW_MODE_HEIGHT - 1 - i) * 3 * WINDOW_MODE_WIDTH;
        memcpy(swap_buffer, formatter->pixels + pixelsReverseLinePointerOffset, WINDOW_MODE_WIDTH * 3);
        memcpy(formatter->pixels + pixelsReverseLinePointerOffset, formatter->pixels + pixelsPointerOffset, WINDOW_MODE_WIDTH * 3);
        memcpy(formatter->pixels + pixelsPointerOffset, swap_buffer, WINDOW_MODE_WIDTH * 3);
    }
}

void formatter_create_string(Formatter *formatter, struct asciibuffer *asciibuffer) {
    asciibuffer_reset(asciibuffer);

    uint8_t currentBgRed = formatter->pixels[0];
    uint8_t currentBgGreen = formatter->pixels[1];
    uint8_t currentBgBlue = formatter->pixels[2];

    asciibuffer_setbgcolor(asciibuffer, currentBgRed, currentBgGreen, currentBgBlue);


    for (int pixel = 0; pixel < WINDOW_MODE_HEIGHT * WINDOW_MODE_WIDTH; ++pixel) {
        uint8_t red = formatter->pixels[pixel * 3];
        uint8_t green = formatter->pixels[pixel * 3 + 1];
        uint8_t blue = formatter->pixels[pixel * 3 + 2];

        if (red != currentBgRed || green != currentBgGreen || blue != currentBgBlue) {
            asciibuffer_setbgcolor(asciibuffer, red, green, blue);
            currentBgRed = red;
            currentBgGreen = green;
            currentBgBlue = blue;
        }
        asciibuffer_writechar(asciibuffer, ' ');
        
        if ((pixel + 1) % WINDOW_MODE_WIDTH == 0) {
            asciibuffer_writechar(asciibuffer, '\n');
        }
    }
}

void formatter_destroy(Formatter *formatter) {
    free(formatter->pixels);
}