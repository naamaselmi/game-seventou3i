#include "menu.h"

SDL_Surface *ecran = NULL;
SDL_Surface *image = NULL;

SDL_Surface *button1 = NULL;
SDL_Surface *button2 = NULL;
SDL_Surface *button3 = NULL;
SDL_Surface *button11 = NULL;
SDL_Surface *button12 = NULL;
SDL_Surface *button13 = NULL;
SDL_Surface *button21 = NULL;
SDL_Surface *button22 = NULL;
SDL_Surface *button23 = NULL;

SDL_Surface *optionsback = NULL;
SDL_Surface *optionsback1 = NULL;
SDL_Surface *optionsback2 = NULL;

SDL_Surface *surfaceTexte = NULL;
SDL_Surface *optionsBackground = NULL;

SDL_Surface *backgrounds[MAX_BACKGROUND_IMAGES];

SDL_Surface *soundbars[SOUND_BAR_IMAGES];

SDL_Surface *musicbars[MUSIC_BAR_IMAGES];

SDL_Surface *loadingbackground[LOADING_IMAGES];
SDL_Surface *loadings[5];
SDL_Surface *gameloadings[GAME_LOADING_IMAGES];

SDL_Surface *fullscreenbutton = NULL;
SDL_Surface *fullscreenbutton1 = NULL;
SDL_Surface *fullscreenbutton2 = NULL;
SDL_Surface *fenetrebutton = NULL;
SDL_Surface *fenetrebutton1 = NULL;
SDL_Surface *fenetrebutton2 = NULL;

SDL_Rect posecranimg;

SDL_Rect posButton1;
SDL_Rect posButton2;
SDL_Rect posButton3;

SDL_Rect posButtonBack;

SDL_Rect posSoundBar;
SDL_Rect posMusicBar;

SDL_Rect posfullbutton;
SDL_Rect poswinbutton;

SDL_Color textColor;
SDL_Rect positiontext;
TTF_Font *font;
Mix_Music *musique;
Mix_Music *sonb;
SDL_Event event;

int bgtotal = 56;
int simtotal = 9;
int pimtotal = 37;
int gimtotal = 30;
int currentbg = 0;
int play = 0;
int option = 0;
int quitter = 0;
int backtomenu = 0;
int fullscreen = 0;
int mouseX, mouseY;
int totalbuttonsmain = 4;
int showOptionsScreen = 0;
int currentbuttonselected = 0;

int SCREEN_WIDTH = 1366;
int SCREEN_HEIGHT = 768;

int current_sound = 6;
int current_music = 6;

int soundbarloaded[SOUND_BAR_IMAGES] = {0};
int musicbarloaded[MUSIC_BAR_IMAGES] = {0};
int bgLoaded[MAX_BACKGROUND_IMAGES] = {0};
int optionsbuttonselected = 0;

int playloaded[LOADING_IMAGES] = {0};
int loading[5] = {0};
int gameloading[GAME_LOADING_IMAGES] = {0};

// INIT

int init() {
    if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO) < 0) {
        printf("Failed to initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) < 0) {
        printf("Failed to initialize SDL_mixer: %s\n", Mix_GetError());
        return 1;
    }

    if (TTF_Init() < 0) {
        printf("Failed to initialize SDL_ttf: %s\n", TTF_GetError());
        return 1;
    }

    return 0;
}

int loadMedia() {
    ecran = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL) {
        printf("Failed to create window: %s.\n", SDL_GetError());
        return 1;
    }
    
    optionsBackground = IMG_Load("options/opbg.png");
    if (optionsBackground == NULL) {
        printf("Failed to load options background image.\n");
        return 1;
    }

    font = TTF_OpenFont("ARCADECLASSIC.TTF", 25);
    if (font == NULL) {
        printf("Failed to load font: %s\n", TTF_GetError());
        return 1;
    }

    button11 = IMG_Load("image/jouer1.png");
    button12 = IMG_Load("image/op1.png");
    button13 = IMG_Load("image/quit1.png");
    button21 = IMG_Load("image/jouer2.png");
    button22 = IMG_Load("image/op2.png");
    button23 = IMG_Load("image/quit2.png");
    button1 = button11;
    button2 = button12;
    button3 = button13;

    optionsback1 = IMG_Load("options/return1.png");
    optionsback2 = IMG_Load("options/return2.png");
    optionsback = optionsback1;

    fenetrebutton1 = IMG_Load("options/win1.png");
    fenetrebutton2 = IMG_Load("options/win2.png");
    fenetrebutton = fenetrebutton1;

    fullscreenbutton1 = IMG_Load("options/full1.png");
    fullscreenbutton2 = IMG_Load("options/full2.png");
    fullscreenbutton = fullscreenbutton1;

    if (button1 == NULL || button2 == NULL || button3 == NULL || 
        optionsback == NULL || fenetrebutton == NULL || fullscreenbutton == NULL) {
        printf("Failed to load button images.\n");
        return 1;
    }
    
    sonb = Mix_LoadMUS("sound/click.mp3");
    if (sonb == NULL) {
        printf("Failed to load music: %s\n", Mix_GetError());
        return 1;
    }

    musique = Mix_LoadMUS("sound/generique.mp3");
    if (musique == NULL) {
        printf("Failed to load music: %s\n", Mix_GetError());
        return 1;
    }

    return 0;
}


int loadBackground(int index) {
    if (index < 0 || index >= MAX_BACKGROUND_IMAGES) {
        printf("Invalid background index: %d\n", index);
        return 1;
    }

    if (bgLoaded[index]) {
        return 0;
    }

    char filename[50];
    snprintf(filename, sizeof(filename), "background/%d.png", index + 1);
    backgrounds[index] = IMG_Load(filename);
    if (!backgrounds[index]) {
        printf("Failed to load background image %s\n", filename);
        return 1;
    }

    bgLoaded[index] = 1;
    return 0;
}

int loadsoundimages(int index)
{
    if (soundbarloaded[index]) {
        return 0;
    }

    char filename[50];
    snprintf(filename, sizeof(filename), "options/%d.png", index);
    soundbars[index] = IMG_Load(filename);
    musicbars[index] = IMG_Load(filename);
    if (!soundbars[index] || !musicbars[index]) {
        fprintf(stderr, "Failed to load sound image %s\n", filename);
        return 1;
    }

    musicbarloaded[index] = 1;
    soundbarloaded[index] = 1;
    return 0;
}

int loadplaybackground(int index)
{
    if (playloaded[index]) {
        return 0;
    }

    char filename[50];
    snprintf(filename, sizeof(filename), "play/%d.png", index + 1);
    loadingbackground[index] = IMG_Load(filename);
    if (!loadingbackground[index]) {
        printf("Failed to load play image %s\n", filename);
        return 1;
    }

    playloaded[index] = 1;
    return 0;
}

int loadloading(int index)
{
     if (loading[index]) {
        return 0;
    }

    char filename[50];
    snprintf(filename, sizeof(filename), "play/l%d.png", index + 1);
    loadings[index] = IMG_Load(filename);
    if (!loadings[index]) {
        printf("Failed to load play image %s\n", filename);
        return 1;
    }

    loading[index] = 1;
    return 0;
}

int loadgameloading(int index)
{
     if (gameloading[index]) {
        return 0;
    }

    char filename[50];
    snprintf(filename, sizeof(filename), "gameloading/%d.png", index + 1);
    gameloadings[index] = IMG_Load(filename);
    if (!gameloadings[index]) {
        printf("Failed to load play image %s\n", filename);
        return 1;
    }

    gameloading[index] = 1;
    return 0;
}

int loadBackgrounds() {
    for (int i = 0; i < bgtotal; ++i) {
        if (loadBackground(i) != 0) {
            return 1;
        }
    }

    for (int i = 0; i < simtotal; ++i) {
        if (loadsoundimages(i) != 0) {
            return 1;
        }
    }

    for (int i = 0; i < pimtotal; ++i) {
        if (loadplaybackground(i) != 0) {
            return 1;
        }
    }

    for (int i = 0; i < 3; ++i) {
        if (loadloading(i) != 0) {
            return 1;
        }
    }
    for (int i = 0; i < gimtotal; ++i) {
        if (loadgameloading(i) != 0) {
            return 1;
        }
    }
    return 0;
}

void handleEvents() {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quitter = 1;
        }
        else if (event.type == SDL_MOUSEMOTION) {
            handleMouseMotion(event.motion.x, event.motion.y);
        }
        else if (event.type == SDL_KEYDOWN) {
            handleKeyDown(event.key.keysym.sym);
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN) {
            handleMouseButtonDown(event.button.x, event.button.y);
        }
    }
}

void handleMouseMotion(int x, int y) {
    mouseX = x;
    mouseY = y;

    if (mouseX >= posButton1.x && mouseX <= posButton1.x + posButton1.w &&
        mouseY >= posButton1.y && mouseY <= posButton1.y + posButton1.h) {
        currentbuttonselected = 1;
    }

    else if (mouseX >= posButton2.x && mouseX <= posButton2.x + posButton2.w &&
             mouseY >= posButton2.y && mouseY <= posButton2.y + posButton2.h) {
        currentbuttonselected = 2;
    }

    else if (mouseX >= posButton3.x && mouseX <= posButton3.x + posButton3.w &&
             mouseY >= posButton3.y && mouseY <= posButton3.y + posButton3.h) {
        currentbuttonselected = 3;
    } else {
        currentbuttonselected = 0;
    }
}

void handleMouseButtonDown(int x, int y) {
    mouseX = x;
    mouseY = y;

    if (mouseX >= posButton1.x && mouseX <= posButton1.x + posButton1.w &&
        mouseY >= posButton1.y && mouseY <= posButton1.y + posButton1.h) {
        currentbuttonselected = 1;
	play = 1;
    }

    else if (mouseX >= posButton2.x && mouseX <= posButton2.x + posButton2.w &&
             mouseY >= posButton2.y && mouseY <= posButton2.y + posButton2.h) {
        currentbuttonselected = 2;
	showOptionsScreen = 1;
    }

    else if (mouseX >= posButton3.x && mouseX <= posButton3.x + posButton3.w &&
             mouseY >= posButton3.y && mouseY <= posButton3.y + posButton3.h) {
        currentbuttonselected = 3;
	quitter = 1 ;
    } else {
        currentbuttonselected = 0;
    }
}


void handleKeyDown(SDLKey key) {
    switch (key) {
        case SDLK_j:
            printf("PLAY STARTED !\n");
	    play = 1 ;
            break;
        case SDLK_o:
            printf("OPTIONS STARTED !\n");
	    showOptionsScreen = 1;
            break;
        case SDLK_q:
            printf("QUIT STARTED !\n");
            quitter = 1;
	    break;
	case SDLK_ESCAPE:
            quitter = 1;
            break;
        case SDLK_RETURN:
            handleReturn();
            break;
        case SDLK_DOWN:
            currentbuttonselected = (currentbuttonselected + 1) % totalbuttonsmain;
            break;
        case SDLK_UP:
            currentbuttonselected = (currentbuttonselected - 1 + totalbuttonsmain) % totalbuttonsmain;
            break;
        default:
            printf("KEY PRESSED : %c\n", key);
            break;
    }
}

void handleReturn() {
    switch (currentbuttonselected) {
        case 1:
            printf("PLAY button pressed!\n");
	    play = 1;
            break;
        case 2:
            printf("OPTIONS button pressed!\n");
	    showOptionsScreen = 1;
            break;
        case 3:
            printf("QUIT button pressed!\n");
            quitter = 1;
            break;
        default:
            break;
    }
}

void updatebuttonslocation()
{
    posButtonBack.x = ((SCREEN_WIDTH - optionsBackground->w) / 2) + 200;
    posButtonBack.y = ((SCREEN_HEIGHT - optionsBackground->h) / 2) + 170;
    posButtonBack.w = optionsback->w;
    posButtonBack.h = optionsback->h;
    
    posSoundBar.x = ((SCREEN_WIDTH - optionsBackground->w) / 2) + 370;
    posSoundBar.y = ((SCREEN_HEIGHT - optionsBackground->h) / 2) + 330;
    posSoundBar.w = soundbars[current_sound]->w;
    posSoundBar.h = soundbars[current_sound]->h;

    posMusicBar.x = ((SCREEN_WIDTH - optionsBackground->w) / 2) + 900;
    posMusicBar.y = ((SCREEN_HEIGHT - optionsBackground->h) / 2) + 330;
    posMusicBar.w = musicbars[current_music]->w;
    posMusicBar.h = musicbars[current_music]->h;

    posfullbutton.x = ((SCREEN_WIDTH - optionsBackground->w) / 2) + 450;
    posfullbutton.y = ((SCREEN_HEIGHT - optionsBackground->h) / 2) + 500;
    posfullbutton.w = fullscreenbutton->w;
    posfullbutton.h = fullscreenbutton->h;

    poswinbutton.x = ((SCREEN_WIDTH - optionsBackground->w) / 2) + 720;
    poswinbutton.y = ((SCREEN_HEIGHT - optionsBackground->h) / 2) + 500;
    poswinbutton.w = fenetrebutton->w;
    poswinbutton.h = fenetrebutton->h;
}

int handlemousedownoptionsmenu(int x, int y) {
    if (x >= posButtonBack.x && x <= posButtonBack.x + posButtonBack.w &&
        y >= posButtonBack.y && y <= posButtonBack.y + posButtonBack.h) {
        showOptionsScreen = 0;
        optionsback = optionsback1;
    }else if (x >= posfullbutton.x && x <= posfullbutton.x + posfullbutton.w &&
              y >= posfullbutton.y && y <= posfullbutton.y + posfullbutton.h) 
          {
              SCREEN_WIDTH = 1920;
	      SCREEN_HEIGHT = 1200;
              fullscreen = 1;
	      ecran = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE | SDL_DOUBLEBUF | SDL_FULLSCREEN);
              showOptionsScreen = 0;
          }
     else if (x >= poswinbutton.x && x <= poswinbutton.x + poswinbutton.w &&
              y >= poswinbutton.y && y <= poswinbutton.y + poswinbutton.h) 
          {
              SCREEN_WIDTH = 1366;
	      SCREEN_HEIGHT = 768;
              fullscreen = 0;
	      ecran = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
	      showOptionsScreen = 0;
          }
    return 0;
}


int handlemousemotionoptionsmenu(int x, int y)
{
    if (x >= posButtonBack.x && x <= posButtonBack.x + posButtonBack.w &&
        y >= posButtonBack.y && y <= posButtonBack.y + posButtonBack.h) 
    {
	  optionsbuttonselected = 1;
    }
    else
         {
          optionsbuttonselected = 0;
         }
    return 0;
}

void handleEventsOptionsMenu() {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quitter = 1;
        }
	else if (event.type == SDL_KEYDOWN)
	{
            switch(event.key.keysym.sym)
            {
                 case SDLK_ESCAPE:
		 {
	             showOptionsScreen = 0;
		 }
		 break;
                 case SDLK_UP:
		 {
	             if (current_sound < 8)
	             {
	                 current_sound++;
			 Mix_Volume(-1, MIX_MAX_VOLUME / 8 * current_sound);
		     }
		 }
		 break;
		 case SDLK_DOWN:
		 {
	             if (current_sound >0)
	             {
	                 current_sound--;
			 Mix_Volume(-1, MIX_MAX_VOLUME / 8 * current_sound);
		     }
		 }
		 break;
                 case SDLK_RIGHT:
		 {
	             if (current_music < 8)
	             {
	                 current_music++;
			 Mix_VolumeMusic(MIX_MAX_VOLUME / 8 * current_music);
		     }
		 }
		 break;
		 case SDLK_LEFT:
		 {
	             if (current_music > 0)
	             {
	                 current_music--;
			 Mix_VolumeMusic(MIX_MAX_VOLUME / 8 * current_music);
		     }
		 }
		 break;
		 default:
		     break;
            }
	}
        else if (event.type == SDL_MOUSEMOTION) {
            handlemousemotionoptionsmenu(event.motion.x, event.motion.y);
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN) {
            handlemousedownoptionsmenu(event.button.x, event.button.y);
        }
    }
}



void loadmediaoptions()
{
    updatebuttonslocation();

    switch(optionsbuttonselected)
    {
	case 1:
	    posButtonBack.x = ((SCREEN_WIDTH - optionsBackground->w) / 2) + 200;
	    posButtonBack.y = ((SCREEN_HEIGHT - optionsBackground->h) / 2) + 175;
	    optionsback = optionsback2;
	    break;
	case 0:
	    optionsback = optionsback1;
	default:
	    break;
    }

    if(fullscreen)
    {
	fullscreenbutton = fullscreenbutton2;
        fenetrebutton = fenetrebutton1;
    }
    else
    {
	fullscreenbutton = fullscreenbutton1;
        fenetrebutton = fenetrebutton2;
    }

    Mix_Volume(-1, MIX_MAX_VOLUME / 8 * current_sound);
    Mix_VolumeMusic(MIX_MAX_VOLUME / 8 * current_music); 

    SDL_BlitSurface(musicbars[current_music], NULL, ecran, &posMusicBar);
    SDL_BlitSurface(soundbars[current_sound], NULL, ecran, &posSoundBar);
    SDL_BlitSurface(fullscreenbutton, NULL, ecran, &posfullbutton);
    SDL_BlitSurface(fenetrebutton, NULL, ecran, &poswinbutton);
    SDL_BlitSurface(optionsback, NULL, ecran, &posButtonBack);

}

void renderOptionsMenu()
{
    SDL_BlitSurface(optionsBackground, NULL, ecran, &posecranimg);
    loadmediaoptions();
    
}

void playloadingscreen()
{	
    for (int i = 0; i < pimtotal;++i)
	{
	    SDL_BlitSurface(loadingbackground[i], NULL, ecran, &posecranimg);
	    SDL_Delay(50);
	    SDL_Flip(ecran);
	}
    for (int i = 0; i < pimtotal;++i)
        {
	    SDL_FreeSurface(loadingbackground[i]);
        }
    for (int i = 0; i < 10;++i)
	{
	    SDL_BlitSurface(loadings[i % 3], NULL, ecran, &posecranimg);
	    SDL_Delay(100);
	    SDL_Flip(ecran);
	}
    for (int i = 0; i < 4;++i)
        {
	    SDL_FreeSurface(loadings[i+1]);
        }
    for (int i = 0; i < gimtotal;++i)
	{
	    SDL_BlitSurface(gameloadings[i], NULL, ecran, &posecranimg);
	    SDL_Delay(100);
	    SDL_Flip(ecran);
	}
    for (int i = 0; i < gimtotal - 1;++i)
        {
	    SDL_FreeSurface(gameloadings[i+1]);
        }
}

void cleanup() {
    for (int i = 0; i < bgtotal; ++i) {
        SDL_FreeSurface(backgrounds[i]);
    }

    SDL_FreeSurface(button1);
    SDL_FreeSurface(button2);
    SDL_FreeSurface(button3);

    Mix_FreeMusic(musique);
    Mix_FreeMusic(sonb);
    Mix_CloseAudio();
    TTF_CloseFont(font);
    TTF_Quit();
    //SDL_Quit();
}

void render() {
    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 0, 0, 0));

    if (showOptionsScreen) {
	renderOptionsMenu();	
    }else {
        posecranimg.x = (SCREEN_WIDTH - backgrounds[currentbg]->w) / 2; 
	posecranimg.y = (SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2; 
        SDL_BlitSurface(backgrounds[currentbg], NULL, ecran, &posecranimg);
        if (image != NULL) {
            SDL_BlitSurface(image, NULL, ecran, &posecranimg);
        }

        textColor.r = 255;
        textColor.g = 255;
        textColor.b = 255;
        
        surfaceTexte = TTF_RenderText_Solid(font, "COPYRIGHT  ALL  RIGHTS  RESERVED  TO  XTEAM", textColor);
        if (surfaceTexte == NULL) {
            printf("Impossible de créer la surface de texte\n");
            return;
        }
        
        int spacecorner = 40;
        
        positiontext.x = spacecorner;
        positiontext.y = SCREEN_HEIGHT - spacecorner;
        SDL_BlitSurface(surfaceTexte , NULL, ecran , &positiontext);
        SDL_FreeSurface(surfaceTexte);

        int button1X = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
        int button1Y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 265;

        int button2X = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
        int button2Y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 415;

        int button3X = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
        int button3Y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 565;

        posButton1.x = button1X;
        posButton1.y = button1Y;
        posButton1.w = button1->w;
        posButton1.h = button1->h;

        posButton2.x = button2X;
        posButton2.y = button2Y;
        posButton2.w = button2->w;
        posButton2.h = button2->h;

        posButton3.x = button3X;
        posButton3.y = button3Y;
        posButton3.w = button3->w;
        posButton3.h = button3->h;

        switch(currentbuttonselected)
        {
        case 0:
            posButton1.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton1.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 265;
            button1 = button11;
            posButton2.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton2.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 415;
            button2 = button12;
            posButton3.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton3.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 565;
            button3 = button13;
            break;
        case 1:
            posButton1.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 527;
            posButton1.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 275;
            button1 = button21;
            posButton2.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton2.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 415;
            button2 = button12;
            posButton3.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton3.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 565;
            button3 = button13;
            break;
        case 2:
            posButton1.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton1.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 265;
            button1 = button11;
            posButton2.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 527;
            posButton2.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 425;
            button2 = button22;
            posButton3.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton3.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 565;
            button3 = button13;
            break;
        case 3:
            posButton1.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton1.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 265;
            button1 = button11;
            posButton2.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 519;
            posButton2.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 415;
            button2 = button12;
            posButton3.x = ((SCREEN_WIDTH - backgrounds[currentbg]->w) / 2) + 527;
            posButton3.y = ((SCREEN_HEIGHT - backgrounds[currentbg]->h) / 2) + 575;
            button3 = button23;
            break;
        default:
            break;
        }
        SDL_BlitSurface(currentbuttonselected == 1 ? button21 : button11, NULL, ecran, &posButton1);
        SDL_BlitSurface(currentbuttonselected == 2 ? button22 : button12, NULL, ecran, &posButton2);
        SDL_BlitSurface(currentbuttonselected == 3 ? button23 : button13, NULL, ecran, &posButton3);
    }

    SDL_Flip(ecran);
}

/* MAIN */

void mainLoop() {
    Mix_PlayMusic(musique, -1);

    while (!quitter && !play) {
        if (showOptionsScreen) {
            handleEventsOptionsMenu();
        } else {
            handleEvents();
        }
        render();
        SDL_Delay(100);
        currentbg = (currentbg + 1) % bgtotal;
    }
    if (quitter){
	cleanup();
	SDL_Quit();
    }else if (play)
	{
	    cleanup();
	    playloadingscreen();
	}
}

