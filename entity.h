#ifndef ENTITY_H
#define ENTITY_H

#include <SDL/SDL.h>
#include <stdbool.h>

#define NUM_MEKLA 10

extern const SDL_Rect positions[NUM_MEKLA];

typedef struct {
    SDL_Surface *mekla[NUM_MEKLA];
    bool checked[NUM_MEKLA];
} Entity;

Entity InitEntity();
void RenderEntity(Entity *this, int xCamera, SDL_Surface *background);
int collision(Entity *this , SDL_Rect* rect1, SDL_Rect* rect2 , int x);
bool collision_Tri (SDL_Rect* rect1, SDL_Rect* rect2);
void liberer_entity(Entity *this, int x);

#endif /* ENTITY_H */

