//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_REPLAY_H
#define CPADROL_REPLAY_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include <stdbool.h>
#include <stdio.h>

void replayGame(int num, TTF_Font *font, SDL_Renderer *renderer, bool *adv, int *ended, char *player1, char *player2, bool fserver, bool fclient,
                int j, char * path, TTF_Font *lfont);

void turnsreplay(char *p, SDL_Renderer *renderer);

void closereplay(FILE *replayfile);

#endif //CPADROL_REPLAY_H
