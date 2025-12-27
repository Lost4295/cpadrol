//
// Created by Ylan on 25/12/2025.
//

#ifndef CPADROL_INCLUDE_H
#define CPADROL_INCLUDE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#ifdef __WIN32__

#include <winsock2.h>

#else
#include <features.h>
#endif



int init(SDL_Window **window, SDL_Renderer *renderer, int w, int h, TTF_Font *font, TTF_Font *lfont, TTF_Font *tfont);


void get_user_vars(TTF_Font *font, SDL_Renderer *renderer,
                   char **player1ps, char *path, int *numm, int *fmauto, int *fmute, int *floop,
                   int *fsy, int *fsm, int *fsz, SDL_Window *window);

void reprint(SDL_Renderer *renderer, TTF_Font *font, int nup, int nus, int num, int numm, bool flocal, bool fserver,
             bool fclient, bool fplay, bool fmplay, bool fmreplay, bool fccolor,
             bool fsettings, bool fmenu, bool fconfig, bool freplay, bool fchmusic, char *inputText, bool ended);


#endif //CPADROL_INCLUDE_H
