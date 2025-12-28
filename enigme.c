#include "enigme.h"

int SCREEN_W = 1366;
int SCREEN_H = 768;

void genererEnigmeFichier(char *NomFichier, enigmeFichier *e)
{

    int compteur_ligne = 1;
    int test = 0;
    srand(time(NULL));
    int question_random_number = (rand() % 11) + 1;

    printf("Random number: %d\n", question_random_number);
    FILE *fp = fopen(NomFichier, "r");
    if (fp == NULL)
    {
        printf("Error opening file\n");
    }
    else
    {
        printf("opened \n");

        while (test == 0)
        {
            fscanf(fp, "%[^?]? %[^.]. %[^.]. %[^.]. %d \n", e->question, e->choix1, e->choix2, e->choix3, &(e->reponse));
            if (compteur_ligne == question_random_number)
            {
                test = 1;
            }
            else
            {
                compteur_ligne++;
            }
        }

        fclose(fp);
    }

    strcat(e->question, "?");


    e->font = TTF_OpenFont("ARCADECLASSIC.TTF", 40);
    if (e->font == NULL)
    {
        printf("Can't open font:  %s\n", SDL_GetError());
    }
    e->color1.r = 255;
    e->color1.g = 255;
    e->color1.b = 255;

    e->color2.r = 255;
    e->color2.g = 255;
    e->color2.b = 255;

    e->SurfaceQuestion = TTF_RenderText_Solid(e->font, e->question, e->color2);

    e->SurfaceChoix1 = TTF_RenderText_Solid(e->font, e->choix1, e->color1);
    e->SurfaceChoix2 = TTF_RenderText_Solid(e->font, e->choix2, e->color1);
    e->SurfaceChoix3 = TTF_RenderText_Solid(e->font, e->choix3, e->color1);

    e->background = IMG_Load("img/bgenigme.png");
    e->Choixbackground = IMG_Load("img/button1.png");
    e->ChoixbackgroundSelected = IMG_Load("img/button2.png");

    e->posBackground.x = 0;
    e->posBackground.y = 0;

    e->posQuestion.x = SCREEN_W / 2 - 330;
    e->posQuestion.y = 200;

    e->posChoix1.x = (SCREEN_W - 350) - e->posbutton1.w /2 + 50;
    e->posChoix1.y = (SCREEN_H / 2 - 110) - e->posbutton1.h /2 + 20;
    e->posChoix2.x = (SCREEN_W - 350) - e->posbutton2.w /2 + 50;
    e->posChoix2.y = (SCREEN_H / 2 + 20) - e->posbutton2.h /2  + 20;    
    e->posChoix3.x = (SCREEN_W - 350) - e->posbutton1.w /2 + 50;
    e->posChoix3.y = (SCREEN_H / 2 + 150) - e->posbutton3.h /2 + 20;

    e->posbutton1.x = SCREEN_W - 350;
    e->posbutton1.y = SCREEN_H / 2 - 110;
    e->posbutton2.x = SCREEN_W - 350;
    e->posbutton2.y = SCREEN_H / 2 + 20;
    e->posbutton3.x = SCREEN_W - 350;
    e->posbutton3.y = SCREEN_H / 2 + 150;

    e->mouse = 0;
    e->choix = -1;
    e->posResultat.x = SCREEN_W / 2 - 200 ; 
    e->posResultat.y = SCREEN_H / 2 + 100 ;

    e->animation = IMG_Load("lmogala.png");
    e->posanimation.x = SCREEN_W / 15 ; 
    e->posanimation.y = SCREEN_H / 4 ; 
    e->posSourceAnimation.x = 0 ; 
    e->posSourceAnimation.y = 0 ; 
    e->posSourceAnimation.w = 11520 / 45 ; 
    e->posSourceAnimation.h = 256 ;  
}

void afficherBackground(enigmeFichier e , SDL_Surface * screen )
{
    SDL_BlitSurface(e.background, NULL, screen, &e.posBackground);

}
void afficherResultat(enigmeFichier e ,SDL_Surface * screen)
{
    SDL_BlitSurface(e.SurfaceResultat, NULL, screen, &e.posResultat); 

}
void afficherEnigmeFichier(enigmeFichier e, SDL_Surface *screen)
{
    SDL_BlitSurface(e.SurfaceQuestion, NULL, screen, &e.posQuestion);

    switch (e.mouse)
    {
    case 0:
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton1);
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton2);
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton3);
        break;

    case 1:
        SDL_BlitSurface(e.ChoixbackgroundSelected, NULL, screen, &(SDL_Rect){.x = e.posbutton1.x + 5 , .y = e.posbutton1.y + 5});
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton2);
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton3);
        break;

    case 2:
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton1);
        SDL_BlitSurface(e.ChoixbackgroundSelected, NULL, screen, &(SDL_Rect){.x = e.posbutton2.x + 5 , .y = e.posbutton2.y + 5});
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton3);
        break;

    case 3:
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton1);
        SDL_BlitSurface(e.Choixbackground, NULL, screen, &e.posbutton2);
        SDL_BlitSurface(e.ChoixbackgroundSelected, NULL, screen, &(SDL_Rect){.x = e.posbutton3.x + 5 , .y = e.posbutton3.y + 5});
        break;
    }
    SDL_BlitSurface(e.SurfaceChoix1, NULL, screen, &e.posChoix1);

    SDL_BlitSurface(e.SurfaceChoix2, NULL, screen, &e.posChoix2);

    SDL_BlitSurface(e.SurfaceChoix3, NULL, screen, &e.posChoix3);
}

void animation(enigmeFichier * e , SDL_Surface * screen )
{
    if (e->posSourceAnimation.x <= 11520)
    {
        e->posSourceAnimation.x += 11520/45 ; 
    }
    else 
    e->posSourceAnimation.x = 0 ; 

    
    SDL_BlitSurface(e->animation , &(e->posSourceAnimation) , screen , &(e->posanimation));

}

void freeEnigmeImages(enigmeFichier *e) {
    SDL_FreeSurface(e->background);
    SDL_FreeSurface(e->Choixbackground);
    SDL_FreeSurface(e->ChoixbackgroundSelected);
    SDL_FreeSurface(e->SurfaceQuestion);
    SDL_FreeSurface(e->SurfaceChoix1);
    SDL_FreeSurface(e->SurfaceChoix2);
    SDL_FreeSurface(e->SurfaceChoix3);
    SDL_FreeSurface(e->animation);
}
