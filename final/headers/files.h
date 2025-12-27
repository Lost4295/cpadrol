//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_FILES_H
#define CPADROL_FILES_H
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include <stdbool.h>
#include <sys/stat.h>

void printFileProperties(struct stat stats);
void print_files(TTF_Font *font, SDL_Renderer *renderer, int num, int maxfiles, int width, int height);
bool file_exists(const char *filename);
int printreplayfiles(int width, int height, TTF_Font *font, SDL_Renderer *renderer);

int printmusicfiles(TTF_Font *font, SDL_Renderer *renderer, int num, int width, int height);
void createConfFile();
int replacer(int line, char *wrline);
long int findSize(const char *filename);

#endif //CPADROL_FILES_H
