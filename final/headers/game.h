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

int createTableau(Global * global);
int InsertCoin(Global *global);
void createtab(Global *global);
int loadTableau(Global *global);
int InsertCoin(Global *global);
void checkSecretPions(int i, int j, Global *global,
                      int flagSecretYlan, int flagSecretMathis, int flagSecretZacharie);
void printTab(Global *global);
void verifyWin(Global *global);
void checkLines(Global *global);

void checkColumns(Global *global);

void checkNull(Global *global);

void checkDiagonals(Global *global);

void endgame(int *wjoueur, int result, SDL_Renderer *renderer, TTF_Font *font, Mix_Chunk *win, Mix_Chunk *lose,
             bool fserver, bool fclient, int j, const int *pj, int ended);
void
print_turn(int *pj, SDL_Renderer *renderer, TTF_Font *lfont, bool fserver, bool fclient, int nuc, bool ended, int j);

#endif //CPADROL_GAME_H
