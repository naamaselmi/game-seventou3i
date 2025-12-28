#include <SDL/SDL_video.h>

typedef struct {
  SDL_Surface *idle[22];
  SDL_Surface *right[15];
  SDL_Surface *left[15];
  int x;
  int y;
  int vx;
  int pose;
} Player;

Player InitPlayer();
void RenderPlayer(const Player*, Uint32, int, SDL_Surface*);
void CleanPlayer(const Player*);
unsigned char Jump(Player*, Uint32, int);
int Move(Player*, unsigned int, unsigned int, Uint32, unsigned char*);

typedef enum PlayerPose {
  IDLE = 0x0,
  LEFT = 0x1,
  RIGHT = 0x2,
  JUMPING = 0x4,
} PlayerPose;
