#include "entity.h"
#include "utils.h"
#include <stdbool.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_stdinc.h>
#include <stdbool.h>
#include <math.h>

const SDL_Rect positions[NUM_MEKLA] = {
    {600, 535},  //0
    {900, 535},  //1
    {1600, 400}, //2
    {1700, 400}, //3
    {2700, 350}, //4
    {3600, 350}, //5
    {4600, 350}, //6
    {5600, 335}, //7
    {5900, 535}, //8
    {6200, 335}, //9
};

Entity InitEntity() {
    SDL_Surface *choclata = loadSurface("img/entity/u1.png", 48, 70);
    SDL_Surface *glace = loadSurface("img/entity/u2.png", 38, 80);
    SDL_Surface *jazar = loadSurface("img/entity/d1.png", 38, 80);
    SDL_Surface *brokoli = loadSurface("img/entity/d2.png", 48, 70);
    SDL_Surface *box = loadSurface("img/entity/box.png", 80, 80);
    
    Entity this = {
        .mekla = {choclata, jazar, choclata, choclata, glace, choclata, box, 
                  glace, jazar, choclata},
        .checked = {false} 
    };
    
    return this;
}


void RenderEntity(Entity *this, int xCamera, SDL_Surface *background) {
    for (int i = 0; i < NUM_MEKLA; ++i) {
        if (this->mekla[i] != NULL) {
            int offset = sin(SDL_GetTicks() / 200.0) * 10;
            SDL_BlitSurface(this->mekla[i], NULL, background, &(SDL_Rect){ .x = xCamera/1.5 + positions[i].x, .y = positions[i].y + offset });
        }
    }
}

void liberer_entity(Entity *this, int x) {
    if (x >= 0 && x < NUM_MEKLA && this->mekla[x] != NULL && !this->checked[x]) {
        SDL_FreeSurface(this->mekla[x]);
    }
}

int collision(Entity *this, SDL_Rect* rect1, SDL_Rect* rect2, int x)
{
    int dx = abs(rect2->x - rect1->x);
    int dy = abs(rect1->y - rect2->y);

    if (dx < 50 && dy < 50)
    {
        this->mekla[x] = NULL;
        this->checked[x] = true;
        return 1;
    }
    return 0;
}



bool collision_Tri (SDL_Rect* rect1, SDL_Rect* rect2)
{
  if (rect1->y >= rect2->y + rect2->h)
    return 0;
  if(rect1->x >= rect2->x + rect2->w)
    return 0;
  if (rect1->y + rect1->h <= rect2->y)
    return 0;
  if (rect1->x + rect1->w <= rect2->x)
    return 0;
  
  return 1;
}
