#include "background.h"
#include "utils.h"
#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_stdinc.h>

int sunpicnumber = 0;

Background InitBackground() {
    Background this = {};
 
      this.back = IMG_Load("img/bg.png");
      this.jbal = IMG_Load("img/jbal.png");
      this.l1 = IMG_Load("img/mland.png");
      this.l2 = IMG_Load("img/bland.png");
      this.l4 = IMG_Load("img/sland.png");
      for (int i = 0; i < NUM_SUN_IMAGES; ++i) {
        char path[50];
        sprintf(path, "img/background/sun%d.png", i);
        this.sun[i] = loadSurface(path, 280, 280);
    }

    return this;
}


void RenderBackground(const Background *this ,int xCamera, SDL_Surface *screen)
{

  SDL_BlitSurface(this->back, NULL, screen,  &(SDL_Rect){ .x = xCamera >> 1 , .y = 768 - 965});
  sunpicnumber++;
  SDL_BlitSurface(this->sun[sunpicnumber % NUM_SUN_IMAGES], NULL, screen, &(SDL_Rect){ .x = 400, .y = -20 });
  SDL_BlitSurface(this->jbal, NULL, screen,  &(SDL_Rect){ .x = xCamera >> 1 , .y = 768 - 965-118 });
   
  SDL_BlitSurface(this->l1,NULL,screen, &(SDL_Rect){ .x = xCamera/1.5 + 2500, .y = 400});
  SDL_BlitSurface(this->l1,NULL,screen, &(SDL_Rect){ .x = xCamera/1.5 + 5400, .y = 400});
  SDL_BlitSurface(this->l1,NULL,screen, &(SDL_Rect){ .x = xCamera/1.5 + 6800, .y = 400});
  SDL_BlitSurface(this->l1,NULL,screen, &(SDL_Rect){ .x = xCamera/1.5 + 7400, .y = 330});
}
