#include <SDL/SDL.h>
#include <SDL/SDL_image.h>

#include "background.h"
#include "enigme.h"
#include "entity.h"
#include "player.h"
#include "utils.h"

// Define constants
#define NUM_ENTITIES 10

const float FPS = 120.0;
const unsigned int WIDTH = 1366;
const unsigned int HEIGHT = 768;

unsigned char running = 1;
int xCamera = 0;
int jumpTime = 0;
unsigned char loop = 0;
unsigned short realScore = 0;
unsigned char heart = 6;
int enigme_start = 0;
int continuer = 1;
int mx, my;

void gameloop(void) {
    SDL_Init(SDL_INIT_EVERYTHING);
    SDL_Surface *screen = SDL_SetVideoMode(WIDTH, HEIGHT, 32, SDL_SWSURFACE);
    SDL_Event event = {};

    unsigned char left = 0, right = 0, leftAR = 0, rightAR = 0, up = 0;
    
    Player player = InitPlayer();
    Entity entity = InitEntity();
    Background background = InitBackground();

    SDL_Surface *numberTextures[10];
    for (int i = 0; i < 10; ++i) {
        char path[50];
        sprintf(path, "img/score/%d.png", i);
        numberTextures[i] = loadSurface(path, 24, 24);
    }

    SDL_Surface *heartTextures[3] = {loadSurface("img/heart0.png", 42, 42),
                                     loadSurface("img/heart1.png", 42, 42),
                                     loadSurface("img/heart2.png", 42, 42)};


    Uint32 currentTime = 0;
    Uint32 deltaTime = 0;

    while (running) {
        deltaTime = SDL_GetTicks() - currentTime;
        currentTime += deltaTime;
        
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = 0;
                    break;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_RIGHT:
                            right = 1;
                            left = 0;
                            break;
                        case SDLK_LEFT:
                            left = 1;
                            right = 0;
                            break;
                        case SDLK_UP:
                            if (up == 0) {
                                up = 1;
                                jumpTime = currentTime;
                            }
                            break;
                        case SDLK_SPACE:
                            heart--;
                            break;
                        default:
                            break;
                    }
                    break;
                case SDL_KEYUP:
                    switch (event.key.keysym.sym) {
                        case SDLK_RIGHT:
                            right = 0;
                            break;
                        case SDLK_LEFT:
                            left = 0;
                            break;
                        default:
                            break;
                    }
                    break;
                default:
                    break;
            }
        }
    
    if (up) up = Jump(&player, currentTime, jumpTime);

    if (heart == 0) {
        running = 0;
    }
    
    xCamera = Move(&player, right, left, deltaTime, &loop);
    

    SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 0, 0, 0));

    for (int i = 0; i < NUM_ENTITIES; i++) {
        if (!entity.checked[i]) {
            SDL_Rect entityRect;
            switch (i) {
                case 0:
                    entityRect = (SDL_Rect){.x = 600, .y = 0};
                    break;
                case 1:
                    entityRect = (SDL_Rect){.x = positions[1].x + 140, .y = 0};
                    break;
                case 2:
                    entityRect =
                        (SDL_Rect){.x = positions[2].x + 500, .y = 120};
                    break;
                case 3:
                    entityRect =
                        (SDL_Rect){.x = positions[3].x + 550, .y = 120};
                    break;
                case 4:
                    entityRect =
                        (SDL_Rect){.x = positions[4].x + 1050, .y = 120};
                    break;
                case 5:
                    entityRect =
                        (SDL_Rect){.x = positions[5].x + 1500, .y = 120};
                    break;
                // box
                case 6:
                    entityRect =
                        (SDL_Rect){.x = positions[6].x + 2000, .y = 120};
                    break;
                case 7:
                    entityRect =
                        (SDL_Rect){.x = positions[7].x + 2500, .y = 120};
                    break;
                case 8:
                    entityRect = (SDL_Rect){.x = positions[8].x + 2650, .y = 0};
                    break;
                case 9:
                    entityRect =
                        (SDL_Rect){.x = positions[9].x + 2800, .y = 130};
                    break;
                default:
                    entityRect = (SDL_Rect){.x = 0, .y = 0, .w = 0, .h = 0};
                    break;
            }

            if (collision(&entity, &(SDL_Rect){.x = player.x, .y = player.y},
                          &entityRect, i)) {
                liberer_entity(&entity, i);
                entity.checked[i] = true;
                if (i != 6) {
                    realScore += 100;
                } else {
                    right = 0;
                    left = 0;
                    enigme_start = 1;
                }
            }
        }
    }

    if (!enigme_start) {
        RenderBackground(&background, xCamera, screen);

        SDL_BlitSurface(numberTextures[realScore % 10], NULL, screen,
                        &(SDL_Rect){.x = WIDTH - 60, .y = 60});
        SDL_BlitSurface(numberTextures[(realScore / 10) % 10], NULL, screen,
                        &(SDL_Rect){.x = WIDTH - 85, .y = 60});
        SDL_BlitSurface(numberTextures[(realScore / 100) % 10], NULL, screen,
                        &(SDL_Rect){.x = WIDTH - 110, .y = 60});
        SDL_BlitSurface(numberTextures[(realScore / 1000) % 10], NULL, screen,
                        &(SDL_Rect){.x = WIDTH - 135, .y = 60});

        SDL_BlitSurface(heartTextures[clamp(heart, 0, 2)], NULL, screen,
                        &(SDL_Rect){.x = WIDTH - 160, .y = 10});
        SDL_BlitSurface(heartTextures[clamp(heart - 2, 0, 2)], NULL, screen,
                        &(SDL_Rect){.x = WIDTH - 110, .y = 10});
        SDL_BlitSurface(heartTextures[clamp(heart - 4, 0, 2)], NULL, screen,
                        &(SDL_Rect){.x = WIDTH - 60, .y = 10});

        RenderEntity(&entity, xCamera, screen);
        RenderPlayer(&player, currentTime, xCamera, screen);
    } else {
        TTF_Init();
        enigmeFichier e;
        genererEnigmeFichier("questions.txt", &e);

        while (continuer) {
            afficherBackground(e, screen);
            animation(&e, screen);
            while (SDL_PollEvent(&event)) {
                switch (event.type) {
                    case SDL_QUIT:
                        continuer = 0;
                        break;
                    case SDL_KEYDOWN:
                        switch (event.key.keysym.sym) {
                            case SDLK_ESCAPE:
                                continuer = 0;
                                break;
                            case SDLK_a:
                                e.mouse = 1;
                                break;
                            case SDLK_z:
                                e.mouse = 2;
                                break;
                            case SDLK_e:
                                e.mouse = 3;
                                break;
                            case SDLK_RETURN:
                                switch (e.mouse) {
                                    case 1:
                                        e.choix = 1;
                                        break;
                                    case 2:
                                        e.choix = 2;

                                        break;
                                    case 3:
                                        e.choix = 3;

                                        break;
                                }
                                break;
                        }
                        break;
                    case SDL_MOUSEMOTION:
                        mx = event.motion.x;
                        my = event.motion.y;
                        if (mx > e.posbutton1.x && mx < e.posbutton1.x + 554 &&
                            my > e.posbutton1.y && my < e.posbutton1.y + 81) {
                            e.mouse = 1;
                        } else if (mx > e.posbutton2.x &&
                                   mx < e.posbutton2.x + 554 &&
                                   my > e.posbutton2.y &&
                                   my < e.posbutton2.y + 81) {
                            e.mouse = 2;
                        } else if (mx > e.posbutton3.x &&
                                   mx < e.posbutton3.x + 554 &&
                                   my > e.posbutton3.y &&
                                   my < e.posbutton3.y + 81) {
                            e.mouse = 3;
                        } else {
                            e.mouse = 0;
                        }
                        break;
                    case SDL_MOUSEBUTTONDOWN:
                        switch (e.mouse) {
                            case 1:
                                e.choix = 1;
                                break;
                            case 2:
                                e.choix = 2;
                                break;
                            case 3:
                                e.choix = 3;
                                break;
                        }
                        break;
                }
            }

            if (e.choix != -1) {
                if (e.choix == e.reponse) {
                    e.SurfaceResultat = TTF_RenderText_Blended(
                        e.font, " VOUS AVEZ GAGNE ", e.color2);
                } else {
                    e.SurfaceResultat = TTF_RenderText_Blended(
                        e.font, " VOUS AVEZ PERDU ", e.color2);
                }
                afficherResultat(e, screen);
                SDL_Flip(screen);
                freeEnigmeImages(&e);
                SDL_Delay(1000);
                continuer = 0;
                enigme_start = 0;
            } else {
                afficherEnigmeFichier(e, screen);
            }
            SDL_Flip(screen);
        }
    }

    SDL_Flip(screen);

    if (1000.0 / FPS > deltaTime) SDL_Delay(1000.0 / FPS - deltaTime);
}

SDL_FreeSurface(screen);
CleanPlayer(&player);
for (int i = 0; i < 10; i++) SDL_FreeSurface(numberTextures[i]);
for (int i = 0; i < 3; i++) SDL_FreeSurface(heartTextures[i]);

SDL_Quit();
}
