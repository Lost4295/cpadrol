//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_REPLAY_H
#define CPADROL_REPLAY_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include <stdbool.h>
#include <stdio.h>

void replayGame(Global *global);

void turnsreplay(char *p, Global* global);

void closereplay(Global * global);

#endif //CPADROL_REPLAY_H
