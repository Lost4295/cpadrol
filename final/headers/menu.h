//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_MENU_H
#define CPADROL_MENU_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"


void print_menu_opts(Global* global, int num);
void print_play_opts(Global* global, int num);

void print_settings_opts(Global *global, int num);

void print_pseudo_maker(Global *global, char *texte);


void chooseClientMenu(char **tab, int num, Global *global, int ccpt);

void printClientMenu(char **tab, Global *global, const int *ccpt, int *fmenu, int *fchserv);

void print_music_title(Global* global, int floop, int fmauto);
void print_ask_auto();
void print_main_title(Global *global);
void print_replay_title(Global* global);

#endif //CPADROL_MENU_H
