//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_AUDIO_H
#define CPADROL_AUDIO_H
#include "SDL2/SDL_mixer.h"
#include "global_state.h"
#include <stdbool.h>

Mix_Chunk *chooseRandSound(Global * global);
void launchMusic(Global* global);
void loadSounds(Global *global);
void *musicFinishedCallback(Global *global);

#endif //CPADROL_AUDIO_H
