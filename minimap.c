#include "utils.h"
#include "minimap.h"

void initminimap(Map* this) {
    this->minimap = loadSurface("img/minimap.png", 400, 200);
    this->miniperso = loadSurface("img/perso_minimap.png", 20, 20);
    this->x = 1366;
    this->y = 768 - 100;
}

void renderMap(SDL_Surface* screen, Map* map) {

    int minimapPosX = screen->w - map->minimap->w;
    int minimapPosY = screen->h - map->minimap->h;

    SDL_Rect minimapRect = {minimapPosX, minimapPosY, map->minimap->w, map->minimap->h};
    SDL_BlitSurface(map->minimap, NULL, screen, &minimapRect);

    SDL_Rect playerRect = {minimapPosX + map->x / 20, minimapPosY + map->y / 20, map->miniperso->w, map->miniperso->h};
    SDL_BlitSurface(map->miniperso, NULL, screen, &playerRect);

    SDL_Flip(screen);
}
