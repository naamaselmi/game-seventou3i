#ifndef MENU_H
#define MENU_H

#include <stdio.h>
#include <SDL/SDL.h>
#include <SDL/SDL_mixer.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>

#define MAX_BACKGROUND_IMAGES 56
#define SOUND_BAR_IMAGES 9
#define MUSIC_BAR_IMAGES 9
#define LOADING_IMAGES 37
#define GAME_LOADING_IMAGES 30

// External variables
extern SDL_Surface *ecran;
extern SDL_Surface *image;
extern SDL_Surface *button1;
extern SDL_Surface *button2;
extern SDL_Surface *button3;
extern SDL_Surface *button11;
extern SDL_Surface *button12;
extern SDL_Surface *button13;
extern SDL_Surface *button21;
extern SDL_Surface *button22;
extern SDL_Surface *button23;
extern SDL_Surface *optionsback;
extern SDL_Surface *optionsback1;
extern SDL_Surface *optionsback2;
extern SDL_Surface *optionsBackground;
extern SDL_Surface *fullscreenbutton;
extern SDL_Surface *fullscreenbutton1;
extern SDL_Surface *fullscreenbutton2;
extern SDL_Surface *fenetrebutton;
extern SDL_Surface *fenetrebutton1;
extern SDL_Surface *fenetrebutton2;
extern SDL_Surface *surfaceTexte;
extern SDL_Rect posecranimg;
extern SDL_Rect posButton1;
extern SDL_Rect posButton2;
extern SDL_Rect posButton3;
extern SDL_Rect posButtonBack;
extern SDL_Rect posSoundBar;
extern SDL_Rect posMusicBar;
extern SDL_Rect posfullbutton;
extern SDL_Rect poswinbutton;
extern SDL_Color textColor;
extern SDL_Rect positiontext;
extern TTF_Font *font;
extern Mix_Music *musique;
extern Mix_Music *sonb;
extern SDL_Event event;
extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;
extern int bgtotal;
extern int currentbg;
extern int play;
extern int option;
extern int quitter;
extern int mouseX, mouseY;
extern int totalbuttonsmain;
extern int currentbuttonselected;
extern int showOptionsScreen;
extern int current_sound;
extern int current_music;
extern int soundbarloaded[SOUND_BAR_IMAGES];
extern int musicbarloaded[MUSIC_BAR_IMAGES];
extern int bgLoaded[MAX_BACKGROUND_IMAGES];
extern int optionsbuttonselected;
extern int playloaded[LOADING_IMAGES];
extern int loading[5];
extern int gameloading[GAME_LOADING_IMAGES];

// Function prototypes
int init();
int loadMedia();
int loadBackgrounds();
void mainLoop();
void handleEvents();
void handleMouseMotion(int x, int y);
void handleKeyDown(SDLKey key);
void handleReturn();
void handleMouseButtonDown(int x, int y);
void update();
void render();
void renderOptionsMenu();
void cleanup();
int loadBackground(int index);
int loadsoundimages(int index);
int loadplaybackground(int index);
int loadloading(int index);
int loadgameloading(int index);
void updatebuttonslocation();
int handlemousedownoptionsmenu(int x, int y);
int handlemousemotionoptionsmenu(int x, int y);
void handleEventsOptionsMenu();
void loadmediaoptions();
void playloadingscreen();

#endif /* MENU_H */

