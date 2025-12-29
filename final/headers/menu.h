//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_MENU_H
#define CPADROL_MENU_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"


void print_menu_opts(Global *global);

void print_play_opts(Global *global);

void print_settings_opts(Global *global);

void print_pseudo_maker(Global *global, char *texte);

void chooseClientMenu(Global *global);

void printClientMenu(Global *global);

void print_music_title(Global *global);

void print_ask_auto();

void print_main_title(Global *global);

void print_replay_title(Global *global);

#endif //CPADROL_MENU_H
