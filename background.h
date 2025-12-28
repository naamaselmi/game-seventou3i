#include <SDL/SDL_video.h>

#define NUM_SUN_IMAGES 40

typedef struct {
  SDL_Surface *back;
  SDL_Surface *jbal;
  SDL_Surface *sun[NUM_SUN_IMAGES]; 
  SDL_Surface *l1;
  SDL_Surface *l2;
  SDL_Surface *l4;
  int x;
  int y;

} Background;


Background InitBackground() ;
void RenderBackground(const Background *this ,int xCamera, SDL_Surface *screen);
