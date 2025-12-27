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
void print_files(Global* global, int num, int maxfiles);
bool file_exists(const char *filename);
int printreplayfiles(Global* global);

int printmusicfiles(Global * global, int num);
void createConfFile();
int replacer(int line, char *wrline);
long int findSize(const char *filename);

#endif //CPADROL_FILES_H
