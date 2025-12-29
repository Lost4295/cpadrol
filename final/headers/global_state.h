//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_GLOBAL_STATE_H
#define CPADROL_GLOBAL_STATE_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "SDL2/SDL_mixer.h"
#include "SDL2/SDL_net.h"
#include <stdbool.h>
#include <stdio.h>

typedef struct AppContext {
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Texture *texture;
    SDL_Texture *text;

    TTF_Font *font;
    TTF_Font *titleFont;
    TTF_Font *littleFont;
    TTF_Font *backgroundFont;

    int width;
    int height;

    int indexSelectedForMenu;
    int indexSelectedForSettings;
    int indexSelectedForPlayMenu;
    int indexSelectedForSelectColumn;
    int indexSelectedForChooseClient;
    int indexSelectedForReplayFile;

    int inPlayMenuScreen;
    int inChoosingReplayScreen;
    int inChoosingColorScreen;
    int inSettingsScreen;
    int inBaseMenuScreen;
    int inChoosingServerScreen;
    int inPlayScreen;
    int inConfigurationScreen;
    int inReplayingScreen;
    int inChoosingMusicScreen; // Flags pour dire où on est dans l'app !!!

} AppContext;
typedef struct UIState {
    // Rectangles immobiles
    SDL_Rect color_rect;
    SDL_Rect color_rect2;
    SDL_Rect color_rect3;
    SDL_Rect color_rect4;

    SDL_Rect hcolor_rect;
    SDL_Rect hcolor_rect2;
    SDL_Rect hcolor_rect3;
    SDL_Rect hcolor_rect4;

    SDL_Rect color_knob1;
    SDL_Rect color_knob2;
    SDL_Rect color_knob3;
    SDL_Rect color_knob4;

    float color_slider_value;
    float color_slider_value2;
    float color_slider_value3;
    float color_slider_value4;

    bool needEnter;
    bool adv;

    char inputText[50];
    char path[50];
    char filename[250];
    char buffer;

} UIState;
typedef struct AudioState {
    Mix_Music *currentMusicMixMusic;

    Mix_Chunk *sound1;
    Mix_Chunk *sound2;
    Mix_Chunk *sound3;
    Mix_Chunk *sound4;

    Mix_Chunk *error;
    Mix_Chunk *win;
    Mix_Chunk *lose;
    Mix_Chunk *actsound;

    int currentMusic;
    int loop;
    int autoMode;
    int mute;
} AudioState;
typedef struct NetworkState {
    TCPsocket tcpSocket;
    char ip[50];
    char *player1ps;
    char *player2ps;


    int isLocal;
    int isServer;
    int isClient;

    int chooseServerMenu;
    char **clientList;
    int clientCount;
} NetworkState;
typedef struct GameState {
    int tableau[6][7];

    int joueur;      // joueur actuel
    int *pj;



    int ended;
    int secret;

    int menu;
    int play;
    int settings;
    int colorMenu;
    int replay;
    int musicMenu;

    int fconfig;
    int autoReplay;

    char *menuOpts[4];
    char *settingsOpts[4];
    char *playOpts[5];

    char **clientTabList;
    int maxFiles;

    FILE *replayFile;

    int first;
} GameState;

typedef struct Consts {
    int DT_REG;
    int colorR;
    int colorG;
    int colorB;
    int colorA;
    unsigned int PORT;

    char *playText;
    char *replayText;
    char *settingsText;
    char *quitText;
    char *hostText;
    char *clientText;
    char *lookupText;
    char *localText;
    char *musicText;
    char *retourText;
    char *rtmText;
    char *mscolorText;
    char *mpseudoText;
    char *loopText;
    char *autooText;

    char *echtoexText;


    SDL_Rect authors;
    SDL_Rect rect;
    SDL_Rect dst;
    SDL_Rect recte;
    SDL_Rect rectt;
    SDL_Rect title;
    SDL_Rect fin;
    SDL_Color black_color;
    SDL_Color red_color;
    SDL_Color yellow_color;
    SDL_Color white_color;

    SDL_Rect color_rect;
    SDL_Rect color_rect2;
    SDL_Rect color_rect3;
    SDL_Rect color_rect4;
    SDL_Rect hcolor_rect;
    SDL_Rect hcolor_rect2;
    SDL_Rect hcolor_rect3;
    SDL_Rect hcolor_rect4;
    bool flagSecretYlan;
    bool flagSecretMathis;
    bool flagSecretZacharie;
} Consts;

typedef struct Global {
    AppContext app;
    UIState ui;
    AudioState audio;
    NetworkState net;
    GameState game;
    Consts consts;
} Global;

Global * init_global_state();
void free_global_state(Global *global);

int init(Global * global);

void get_user_vars(Global* global);

void reprint(Global *global);

#endif //CPADROL_GLOBAL_STATE_H
