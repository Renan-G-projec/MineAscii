// Ad Maiorem Dei Gloriam!
#include "graphics/asciirenderer.h"

AsciiRenderer asciirenderer_init(uint16_t screenWidth, uint16_t screenHeight) {
    AsciiRenderer asciirenderer;

    asciirenderer.pixels = malloc(sizeof(char) * screenHeight * screenWidth * PIXEL_SIZE_IN_BYTES);
    if (!asciirenderer.pixels) {
        printf("Error: Insuficient memory to allocate for the asciirenderer (pixels).\n");
        exit(1);
    }

    asciirenderer.lastFramePixels = malloc(sizeof(char) * screenHeight * screenWidth * PIXEL_SIZE_IN_BYTES);
    if (!asciirenderer.pixels) {
        free(asciirenderer.pixels);
        printf("Error: Insuficient memory to allocate for the asciirenderer (lastFramePixels).\n");
        exit(1);
    }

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
        ree(asciirenderer.pixels);
        free(asciirenderer.lastFramePixels);
        free(asciirenderer.mountedString);
        printf("Error: Insuficient memory to allocate for the asciirenderer (changedPixelsPosition).\n");
        exit(1);
    }
    asciirenderer.changedPixelsPosition[0] = 0;
    asciirenderer.changedPixelsPosition = screenWidth * screenHeight;
    asciirenderer.numChangedPixelsPosition = 1; // One change for the initial frame

    asciirenderer.mountedStringSize = 0;

    asciirenderer.screenWidth = screenWidth;
    asciirenderer.screenHeight = screenHeight;
    return asciirenderer;
}

void asciirenderer_destroy(AsciiRenderer *asciirenderer) {
    free(asciirenderer->pixels);
    free(asciirenderer->lastFramePixels);
    free(asciirenderer->mountedString);
    free(asciirenderer->changedPixelsPosition);
}