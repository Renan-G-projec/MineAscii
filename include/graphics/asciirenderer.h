// Ad Maiorem Dei Gloriam!

// The purpose of this file is receiveing pixels and mounting a optiomize string with tree shaking

#ifndef ASCIIRENDERER_H
#define ASCIIRENDERER_H

#include <stdint.h>
#include <stdlib.h>

typedef struct {
    char *pixels;
    char *lastFramePixels;

    char *mountedString;
    uint32_t mountedStringSize;

    uint16_t screenWidth; // For putting thae \n character and resetting the color
    uint16_t screenHeight; 
} AsciiRenderer;

// Initializes and allocated memory to the asciirenderer
AsciiRenderer asciirenderer_init(uint16_t screenWidth, uint16_t screenHeight);

// Copy the pixels, mount and print the formatted string
void asciirenderer_render(AsciiRenderer *);

// Copy the pixels from the current OpenGL context.
void asciirenderer_copy_pixels(AsciiRenderer *);

// Prints the formatted string to the terminal
void asciirenderer_print_pixels(AsciiRenderer *);

// Frees the memory allocated to the string and pixel buffers
void asciirenderer_destroy(AsciiRenderer *);

#endif
