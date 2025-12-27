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

void print_ip_renderer(TTF_Font *font, SDL_Renderer *renderer, char *texte);
SDL_Texture *loadImage(const char path[], SDL_Renderer *renderer);


int setWindowColor(SDL_Renderer *renderer, SDL_Color color);

void printText(TTF_Font *font, SDL_Renderer *renderer, SDL_Color color, char *texte, SDL_Rect *dest, SDL_Color bgcolor);
int SDL_RenderFillCircle(SDL_Renderer *renderer, int x, int y, int radius);
void print_color(SDL_Renderer *renderer, TTF_Font *font, float color_slider_value, float color_slider_value2,
                 float color_slider_value3, float color_slider_value4, SDL_Rect color_rect, SDL_Rect color_rect2,
                 SDL_Rect color_rect3, SDL_Rect color_rect4, SDL_Rect color_knob, SDL_Rect color_knob2,
                 SDL_Rect color_knob3, SDL_Rect color_knob4);

int convertvalue(int v);

#endif //CPADROL_GRAPHICS_H
