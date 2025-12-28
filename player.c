#include "player.h"
#include "utils.h"
#include <SDL/SDL_stdinc.h>

Player InitPlayer() {
    Player this = {};

    for (int i = 0; i < 22; ++i) {
        char path[50];
        sprintf(path, "img/perso/stand/%d.png", i);
        this.idle[i] = loadSurface(path, 70, 120);
    }

    for (int i = 0; i < 15; ++i) {
        char path[50];
        sprintf(path, "img/perso/right/right_%d.png", i);
        this.right[i] = loadSurface(path, ((i >= 3 && i <= 8) || i >=12) ? 74 : 70, 120);
    }

    for (int i = 0; i < 15; ++i) {
        char path[50];
        sprintf(path, "img/perso/left/%d.png", i);
        this.left[i] = loadSurface(path, ((i >= 3 && i <= 8) || i >=12) ? 74 : 70, 120);
    }

    return this;
}


void RenderPlayer(const Player *this, Uint32 currentTime, int xCamera, SDL_Surface *screen)
{
  if (this->pose & RIGHT)
      SDL_BlitSurface(
        this->right[(currentTime >> 6) % 15],
        NULL,
        screen,
        &(SDL_Rect){ .x = this->vx + xCamera, .y = 535 - this->y }
      );
    else if (this->pose && LEFT)
      SDL_BlitSurface(
        this->left[(currentTime >> 6) % 15],
        NULL,
        screen,
        &(SDL_Rect){ .x = this->vx + xCamera, .y = 535 - this->y }
      );
    else
      SDL_BlitSurface(
        this->idle[(currentTime >> 5) % 22],
        NULL,
        screen,
        &(SDL_Rect){ .x = this->vx + xCamera, .y = 535 - this->y }
      );
}

void CleanPlayer(const Player *this)
{
  for (int i = 0; i < 22; i++) SDL_FreeSurface(this->idle[i]);
  for (int i = 0; i < 15; i++) SDL_FreeSurface(this->left[i]);
  for (int i = 0; i < 15; i++) SDL_FreeSurface(this->right[i]);
}

unsigned char Jump(Player *this, Uint32 currentTime, int jumpTime)
{
  int jumphigh = 200;
  int t = currentTime - jumpTime;
      t = (t >> 5) - 12;
      t = jumphigh - t * t;
      this->y = t;
      if (this->y < 0) {
        this->y = 0;
        return 0;
      }
    return 1;
}

int Move(Player *this, unsigned int right, unsigned int left, Uint32 deltaTime, unsigned char *loop) {
    this->pose = IDLE;

    if (right) {
        this->x += deltaTime >> 1;
        this->pose = RIGHT;
    }
    if (left) {
        this->x -= deltaTime >> 1;
        this->pose = LEFT;
    }

    if (this->x < 0)
        this->x = 0;
    if (this->x > 12350)
        this->x = 12350;

    this->vx = this->x;
    if (this->vx > 12350) {
        this->vx -= 12350 - 7670;
        *loop = 1;
    } else if (this->vx < 7670 && *loop) {
        this->vx += 12350 - 7670;
    }

    return this->vx < 380 ? 0 : 380 - this->vx;
}
