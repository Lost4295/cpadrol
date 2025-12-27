//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_AUDIO_H
#define CPADROL_AUDIO_H
#include "SDL2/SDL_mixer.h"
#include <stdbool.h>

Mix_Chunk *chooseRandSound(Mix_Chunk *sound1, Mix_Chunk *sound2, Mix_Chunk *sound3, Mix_Chunk *sound4);
void launchmusic(int i, bool floop, bool fmute, struct _Mix_Music *actmusic);
void
loadSounds(Mix_Chunk *sound1, Mix_Chunk *sound2, Mix_Chunk *sound3, Mix_Chunk *sound4, Mix_Chunk *error, Mix_Chunk *win,
           Mix_Chunk *lose);
void *musicFinishedCallback(int numm, bool fmute);


#endif //CPADROL_AUDIO_H
