//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_AUDIO_H
#define CPADROL_AUDIO_H
#include "SDL2/SDL_mixer.h"
#include "global_state.h"
#include <stdbool.h>

Mix_Chunk *chooseRandSound(Global * global);
void launchMusic(int i, bool flagLoop, bool flagMute, struct _Mix_Music *actmusic);
void loadSounds(Global *global);
void *musicFinishedCallback(int currentMusic, bool flagMute);


#endif //CPADROL_AUDIO_H
