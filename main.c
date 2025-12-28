#include <stdio.h>
#include "menu.h"
#include "game.h"

int main(int argc, char** argv)
{
    if (init() != 0) {
        fprintf(stderr, "Failed to initialize.\n");
        return 1;
    }

    if (loadMedia() != 0) {
        fprintf(stderr , "Failed to load media.\n");
        return 1;
    }

    if (loadBackgrounds() != 0) {
        fprintf(stderr, "Failed to load backgrounds.\n");
        return 1;
    }

    //mainLoop();
    gameloop();

    cleanup();

    return 0;
}

