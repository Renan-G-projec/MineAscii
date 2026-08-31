// Ad Maiorem Dei Gloriam!
#include "graphics/asciirenderer.h"

AsciiRenderer asciirenderer_init(uint16_t screenWidth, uint16_t screenHeight) {
    AsciiRenderer asciirenderer;

    asciirenderer.pixels = malloc(sizeof(char) * screenHeight * screenWidth * PIXEL_SIZE_IN_BYTES);
    if (!asciirenderer.pixels) {
        printf("Error: Insuficient memory to allocate for the asciirenderer (pixels).\n");
        exit(1);
    }
    memset(asciirenderer.pixels, 0, sizeof(char) * screenHeight * screenWidth * PIXEL_SIZE_IN_BYTES);
    
    asciirenderer.lastFramePixels = malloc(sizeof(char) * screenHeight * screenWidth * PIXEL_SIZE_IN_BYTES);
    if (!asciirenderer.lastFramePixels) {
        free(asciirenderer.pixels);
        printf("Error: Insuficient memory to allocate for the asciirenderer (lastFramePixels).\n");
        exit(1);
    }
    memset(asciirenderer.lastFramePixels, 0, sizeof(char) * screenHeight * screenWidth * PIXEL_SIZE_IN_BYTES);

    uint16_t numNewLines = screenHeight;
    size_t stringAllocatedSize = sizeof(char) * screenWidth * screenHeight * ESCAPE_RGB_SEQUENCE_SIZE + numNewLines + ESCAPE_FORMAT_CLEAR_SIZE;
    asciirenderer.mountedString = malloc(stringAllocatedSize);
    if (!asciirenderer.mountedString) {
        free(asciirenderer.pixels);
        free(asciirenderer.lastFramePixels);
        printf("Error: Insuficient memory to allocate for the asciirenderer (mountedString).\n");
        exit(1);
    }

    asciirenderer.changedPixelsPosition = malloc(sizeof(uint16_t) * 2 * screenHeight * (screenWidth / 2)); // Worst case scenario is a chess like pattern
    if (!asciirenderer.changedPixelsPosition) {
        free(asciirenderer.pixels);
        free(asciirenderer.lastFramePixels);
        free(asciirenderer.mountedString);
        printf("Error: Insuficient memory to allocate for the asciirenderer (changedPixelsPosition).\n");
        exit(1);
    }
    asciirenderer.changedPixelsPosition[0] = 0;
    asciirenderer.changedPixelsPosition[1] = screenWidth * screenHeight;
    asciirenderer.numChangedPixelsPosition = 1; // One change for the initial frame

    asciirenderer.swapBuffer = malloc(sizeof(char) * PIXEL_SIZE_IN_BYTES * screenWidth);
    if (!asciirenderer.swapBuffer) {
        free(asciirenderer.pixels);
        free(asciirenderer.lastFramePixels);
        free(asciirenderer.mountedString);
        free(asciirenderer.changedPixelsPosition);
        printf("Error: Insuficient memory to allocate for the asciirenderer (swapBuffer).\n");
        exit(1);
    }

    asciirenderer.mountedStringSize = 0;

    asciirenderer.screenWidth = screenWidth;
    asciirenderer.screenHeight = screenHeight;
    return asciirenderer;
}

void asciirenderer_copy_pixels(AsciiRenderer *asciirenderer) {
    memcpy(asciirenderer->lastFramePixels, asciirenderer->pixels, asciirenderer->screenWidth * asciirenderer->screenHeight * PIXEL_SIZE_IN_BYTES);
    glReadPixels(0, 0, asciirenderer->screenWidth, asciirenderer->screenHeight, GL_RGB, GL_UNSIGNED_BYTE, asciirenderer->pixels);
    
    // OpenGL reads the pixel from bottom left corner. SO we need to invert the pixels order
    for (int i = 0; i < asciirenderer->screenHeight / 2; ++i) {

        int pixelsPointerOffset = i * PIXEL_SIZE_IN_BYTES * asciirenderer->screenWidth;
        int pixelsReverseLinePointerOffset = (asciirenderer->screenHeight - 1 - i) * PIXEL_SIZE_IN_BYTES * asciirenderer->screenWidth;
        memcpy(asciirenderer->swapBuffer, asciirenderer->pixels + pixelsReverseLinePointerOffset, asciirenderer->screenWidth * PIXEL_SIZE_IN_BYTES);
        memcpy(asciirenderer->pixels + pixelsReverseLinePointerOffset, asciirenderer->pixels + pixelsPointerOffset, asciirenderer->screenWidth * PIXEL_SIZE_IN_BYTES);
        memcpy(asciirenderer->pixels + pixelsPointerOffset, asciirenderer->swapBuffer, asciirenderer->screenWidth * PIXEL_SIZE_IN_BYTES);
    }
}

void asciirenderer_tree_shake(AsciiRenderer *asciirenderer) {
    bool isChanging = false;
    asciirenderer->numChangedPixelsPosition = 0;

    for (int pixel = 0; pixel < asciirenderer->screenWidth * asciirenderer->screenHeight; ++pixel) {
        uint8_t currentPixelRed = asciirenderer->pixels[pixel * PIXEL_SIZE_IN_BYTES];
        uint8_t currentPixelGreen = asciirenderer->pixels[pixel * PIXEL_SIZE_IN_BYTES + 1];
        uint8_t currentPixelBlue = asciirenderer->pixels[pixel * PIXEL_SIZE_IN_BYTES + 2];
        
        uint8_t previousPixelRed = asciirenderer->lastFramePixels[pixel * PIXEL_SIZE_IN_BYTES];
        uint8_t previousPixelGreen = asciirenderer->lastFramePixels[pixel * PIXEL_SIZE_IN_BYTES + 1];
        uint8_t previousPixelBlue = asciirenderer->lastFramePixels[pixel * PIXEL_SIZE_IN_BYTES + 2];
        
        if (currentPixelRed != previousPixelRed || currentPixelGreen != previousPixelGreen || currentPixelBlue != previousPixelBlue) {
            if (isChanging) {
                asciirenderer->changedPixelsPosition[asciirenderer->numChangedPixelsPosition * 2 - 1]++;
            } else {
                asciirenderer->changedPixelsPosition[asciirenderer->numChangedPixelsPosition * 2] = pixel;
                asciirenderer->changedPixelsPosition[asciirenderer->numChangedPixelsPosition * 2 + 1] = 1;
                asciirenderer->numChangedPixelsPosition++;
                isChanging = true;
            }

        } else {
            isChanging = false;
        }
    }

    return;
}

void asciirenderer_format_string(AsciiRenderer *asciirenderer) {
    asciirenderer->mountedStringSize = 0;
    for (int i = 0; i < asciirenderer->numChangedPixelsPosition; ++i) {
        uint16_t changedX, changedY;
        changedX = asciirenderer->changedPixelsPosition[i * 2] % asciirenderer->screenWidth;
        changedY = asciirenderer->changedPixelsPosition[i * 2] / asciirenderer->screenWidth;
        
        int writtenChars = sprintf(asciirenderer->mountedString + asciirenderer->mountedStringSize, "\033[%d;%dH", changedY + 1, changedX + 1);
        asciirenderer->mountedStringSize += writtenChars;

        uint8_t currentRed = 0, currentBlue = 0, currentGreen = 0;
        bool startedMounting = false;

        int numPixelsChanged = asciirenderer->changedPixelsPosition[i * 2 + 1];
        for (int pixel = 0; pixel < numPixelsChanged; ++pixel) {
            uint16_t pixelIndex = (changedY * asciirenderer->screenWidth + changedX + pixel) * PIXEL_SIZE_IN_BYTES;
            uint8_t red = asciirenderer->pixels[pixelIndex++];
            uint8_t green = asciirenderer->pixels[pixelIndex++];
            uint8_t blue = asciirenderer->pixels[pixelIndex];
            
            
            if (pixel > 0 && (changedX + pixel) % asciirenderer->screenWidth == 0) {
                strncpy(asciirenderer->mountedString + asciirenderer->mountedStringSize, "\033[0m\n", 5);
                asciirenderer->mountedStringSize += 5;
                startedMounting = false;
            }

            if (!startedMounting || (red != currentRed || green != currentGreen || blue != currentBlue)) {
                currentRed = red;
                currentGreen = green;
                currentBlue = blue;
                startedMounting = true;
                asciirenderer->mountedStringSize += snprintf(asciirenderer->mountedString + asciirenderer->mountedStringSize, ESCAPE_RGB_SEQUENCE_SIZE, "\033[48;2;%d;%d;%dm", red, green, blue);
            }

            asciirenderer->mountedString[asciirenderer->mountedStringSize++] = ' ';
        }
    }
}

void asciirenderer_print_pixels(AsciiRenderer *asciirenderer) {
    write_syscall(asciirenderer->mountedString, asciirenderer->mountedStringSize);
}

void asciirenderer_render(AsciiRenderer *asciirenderer) {
    asciirenderer_copy_pixels(asciirenderer);
    asciirenderer_tree_shake(asciirenderer);
    asciirenderer_format_string(asciirenderer);
    asciirenderer_print_pixels(asciirenderer);
}

void asciirenderer_destroy(AsciiRenderer *asciirenderer) {
    free(asciirenderer->pixels);
    free(asciirenderer->lastFramePixels);
    free(asciirenderer->mountedString);
    free(asciirenderer->changedPixelsPosition);
    free(asciirenderer->swapBuffer);
}