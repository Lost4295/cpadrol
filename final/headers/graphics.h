//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_GRAPHICS_H
#define CPADROL_GRAPHICS_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_image.h"
#include "SDL2/SDL_ttf.h"
#include <stdbool.h>

void print_bg(Global* global);

void print_ip_renderer(Global* global, char *texte);
SDL_Texture *loadImage(const char path[], SDL_Renderer *renderer);


int setWindowColor(SDL_Renderer *renderer, SDL_Color color);

void printText(TTF_Font *font, SDL_Renderer *renderer, SDL_Color color, char *texte, SDL_Rect *dest, SDL_Color backgroundColor);
int SDL_RenderFillCircle(Global *global, int x, int y, int radius);
int printChooseArrow(Global * global, int num);
void print_color(Global *global);

int convertValue(int v);

#endif //CPADROL_GRAPHICS_H
