//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_MENU_H
#define CPADROL_MENU_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"


void print_menu_opts(Global* global, int num);
void print_play_opts(Global* global, int num);

void print_settings_opts(TTF_Font *font, SDL_Renderer *renderer, char **settingsmenu, int num);

void print_pseudo_maker(TTF_Font *font, SDL_Renderer *renderer, char *texte);

int printChooseArrow(SDL_Renderer *renderer, int num);

void
chooseClientMenu(char **tab, int numberChosen, SDL_Renderer *renderer, TTF_Font *font, int width, int height, int ccpt);

void
printClientMenu(char **tab, SDL_Renderer *renderer, TTF_Font *font, int width, int height, const int *ccpt, int *fmenu,
                int *fchserv);

void print_music_title(TTF_Font *font, SDL_Renderer *renderer, int floop, int fmauto);

void print_ask_auto();
void print_main_title(Global *global);
void print_replay_title(SDL_Renderer *renderer, TTF_Font *font);

#endif //CPADROL_MENU_H
