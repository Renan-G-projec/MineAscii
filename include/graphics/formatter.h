// Ad Maiorem Dei Gloriam!
// The purpose of this file is to control the AsciiBuffer and optimize the color switching
#ifndef FORMATTER_H
#define FORMATTER_H

#include <glad/glad.h>

#include <string.h>
#include "configs.h"
#include "asciibuffer.h"

typedef struct {
    unsigned char *pixels;
} Formatter;

// Initializes the formater and 
Formatter formatter_init(void);

// Copies the pixels from the screen
void formatter_get_pixels(Formatter *);

// Created the string in the asciibuffer
void formatter_create_string(Formatter *, struct asciibuffer *asciibuffer);

// Destroys and frees the memory
void formatter_destroy(Formatter *);

#endif