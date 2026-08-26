// Ad Maiorem Dei Gloriam!

// The purpose of this file is receiveing pixels and mounting a optiomize string with tree shaking

#ifndef ASCIIRENDERER_H
#define ASCIIRENDERER_H

// Used by RGB
#define PIXEL_SIZE_IN_BYTES 3
// Size for the worst case scenario, where all teh colors need 3 characters
#define ESCAPE_RGB_SEQUENCE_SIZE 20
// Used after newlines to prevent terminal bugs
#define ESCAPE_FORMAT_CLEAR_SIZE 4

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h> 
#include <unistd.h>

#include <glad/glad.h>

#define write_syscall(str, num) write(STDOUT_FILENO, str, num)

typedef struct {
    char *pixels;
    char *lastFramePixels;
    char *mountedString;

    char *swapBuffer; // Used for inverting the lines in openGL

    uint16_t *changedPixelsPosition; // Represents an array of the position of the changed pixels. Starts at red and the following index is how many changed.

    uint32_t mountedStringSize;
    uint16_t numChangedPixelsPosition;
    uint16_t screenWidth; // For putting the \n character and resetting the color
    uint16_t screenHeight;
} AsciiRenderer;

// Initializes and allocated memory to the asciirenderer
AsciiRenderer asciirenderer_init(uint16_t screenWidth, uint16_t screenHeight);

// Copy the pixels, mount and print the formatted string
void asciirenderer_render(AsciiRenderer *);

// Copy the pixels from the current OpenGL context.
void asciirenderer_copy_pixels(AsciiRenderer *);

// Compare the current frame to the last
void asciirenderer_tree_shake(AsciiRenderer *);

// Formats the string
void asciirenderer_format_string(AsciiRenderer *);

// Prints the formatted string to the terminal
void asciirenderer_print_pixels(AsciiRenderer *);

// Frees the memory allocated to the string and pixel buffers
void asciirenderer_destroy(AsciiRenderer *);

#endif
