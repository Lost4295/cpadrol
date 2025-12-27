//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_GAME_H
#define CPADROL_GAME_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_mixer.h"
#include "SDL2/SDL_ttf.h"
#include <stdbool.h>
#include <stdio.h>

int createTableau(SDL_Renderer *renderer);
void createtab(int **tableau);
int loadTableau(SDL_Renderer *renderer, int **tableau);
int InsertCoin(SDL_Renderer *renderer, int num, FILE *replayfile, Mix_Chunk *error, Mix_Chunk *actsound, TTF_Font *font,
               int *pj, bool fmute, int **tableau, int joueur);
void checkSecretPions(int i, int j, SDL_Renderer *renderer, int **tableau, bool fserver, bool fclient, char *player2ps,
                      int fsy, int fsm, int fsz);
void printtab(int **tableau);
void verifywin(int *joueur, int **tableau);
void checkligne(int *joueur, int **tableau);

void checkcol(int *joueur, int **tableau);

void checknull();

void checkdiag(const int *joueur, int **tableau);

void endgame(int *wjoueur, int result, SDL_Renderer *renderer, TTF_Font *font, Mix_Chunk *win, Mix_Chunk *lose,
             bool fserver, bool fclient, int j, const int *pj, int ended);
void
print_turn(int *pj, SDL_Renderer *renderer, TTF_Font *lfont, bool fserver, bool fclient, int nuc, bool ended, int j);

#endif //CPADROL_GAME_H
