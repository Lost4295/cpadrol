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

int createTableau(Global *global);

int InsertCoin(Global *global, int insertedColumn);

void createTab(Global *global);

int loadTableau(Global *global);

void checkSecretPions(int i, int j, Global *global);

void printTab(Global *global);

void verifyWin(Global *global);

void checkLines(Global *global);

void checkColumns(Global *global);

void checkNull(Global *global);

void checkDiagonals(Global *global);

void endgame(int joueurGagnant, int result, Global *global);

void print_turn(Global *global, int nuc);

#endif //CPADROL_GAME_H
