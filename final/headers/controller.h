//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_CONTROLLER_H
#define CPADROL_CONTROLLER_H

#include "SDL2/SDL.h"

SDL_GameController *findController();

SDL_JoystickID getControllerInstanceID(SDL_GameController *controller);

#endif //CPADROL_CONTROLLER_H
