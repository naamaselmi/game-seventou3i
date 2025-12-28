#include "utils.h"
#include <SDL/SDL_image.h>

SDL_Surface* loadSurface(const char* path, int width, int height) {
    SDL_Surface* loadedSurface = IMG_Load(path);
    if (!loadedSurface) {
        printf("Unable to load image %s! SDL_image Error: %s\n", path, IMG_GetError());
        return NULL;
    }

    if (width != loadedSurface->w || height != loadedSurface->h) {
        SDL_Surface* resizedSurface = SDL_CreateRGBSurface(loadedSurface->flags, width, height,
                                                           loadedSurface->format->BitsPerPixel,
                                                           loadedSurface->format->Rmask,
                                                           loadedSurface->format->Gmask,
                                                           loadedSurface->format->Bmask,
                                                           loadedSurface->format->Amask);
        if (!resizedSurface) {
            printf("Unable to create resized surface! SDL Error: %s\n", SDL_GetError());
            SDL_FreeSurface(loadedSurface);
            return NULL;
        }

        if (SDL_SoftStretch(loadedSurface, NULL, resizedSurface, NULL) != 0) {
            printf("Unable to resize image! SDL Error: %s\n", SDL_GetError());
            SDL_FreeSurface(loadedSurface);
            SDL_FreeSurface(resizedSurface);
            return NULL;
        }

        SDL_FreeSurface(loadedSurface);
        loadedSurface = resizedSurface;
    }

    return loadedSurface;
}

int max(int a, int b) { return a > b ? a : b; }
int min(int a, int b) { return a < b ? a : b; }
int clamp(int x, int m, int M) { return max(m, min(x, M)); }
