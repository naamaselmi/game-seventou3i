#include <stdio.h>
#include <stdlib.h>

typedef struct {
  SDL_Surface *minimap;
  SDL_Surface *miniperso;
  int x;
  int y;

} Map;


void initminimap(Map* this) ;
void renderMap(SDL_Surface* screen, Map* map);
