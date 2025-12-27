//
// Created by Ylan on 25/12/2025.
//

#ifndef CPADROL_CONSTS_H
#define CPADROL_CONSTS_H
#define SECRET "EEEE"
#define ID_SIZE 20
#define IP_SIZE 16
#define IP_BUFFER_LEN 100
#define BUFFER_SIZE 1000
#define MUSIC 2
#define LOOP 3
#define MUTE 4
#define PSEUDO 1
int DT_REG = 8;
#define DT_REG DT_REG
#define RED 5
#define GREEN 6
#define BLUE 7
#define ALPHA 8
#define ROUGE "\033[31;01;51m"
#define JAUNE "\033[33;01m"
#define BLANC "\033[37;07m"
#define NOIR "\033[30;01m"
#define VERT "\033[32;01m"
#define BLEU "\033[34;01m"
#define END "\033[00m"
#define ROUGEW "\033[31;42;01;51m"
#define JAUNEW "\033[33;42;01m"

int colorR = 20;
int colorG = 25;
int colorB = 25;
int colorA = 145;
unsigned int PORT = 42069;

char *playText = "Play";
char *replayText = "Regarder une rediffusion";
char *settingsText = "Paramètres";
char *quitText = "Quitter";
char *hostText = "Héberger la connexion";
char *clientText = "Se connecter à un serveur";
char *lookupText = "Chercher un serveur";
char *localText = "Jouer à deux en local";
char *musicText = "Changer de musique";
char *retourText = "Retour";
char *rtmText = "Retour au Menu";
char *mscolorText = "Modifier la couleur de l'écran";
char *mpseudoText = "Modifier le pseudo";
char *loopText = "(L)oop la musique";
char *autooText = "Lecture (A)utomatique";

char *echtoexText = "Appuyez sur Echap pour quitter";

#include "SDL2/SDL.h"

SDL_Rect authors = {0, 400, 100, 100};
SDL_Rect rect = {100, 100, 100, 100}, dst = {0, 0, 0, 0}, recte = {100, 140, 100, 100}, rectt = {100, 200, 100, 100};
SDL_Rect title = {350, 15, 100, 100};
SDL_Rect fin = {0, 450, 100, 100};
SDL_Color black_color = {0, 0, 0, 255};
SDL_Color red_color = {255, 0, 0, 255};
SDL_Color yellow_color = {255, 255, 0, 255};
SDL_Color white_color = {255, 255, 255, 255};

const SDL_Rect color_rect = {(640 - 500) / 2, 200, 500, 20};
const SDL_Rect color_rect2 = {(640 - 500) / 2, 350, 500, 20};
const SDL_Rect color_rect3 = {(640 - 500) / 2, 500, 500, 20};
const SDL_Rect color_rect4 = {(640 - 500) / 2, 650, 500, 20};
const SDL_Rect hcolor_rect = {(640 - 500) / 2, 180, 500, 60};
const SDL_Rect hcolor_rect2 = {(640 - 500) / 2, 330, 500, 60};
const SDL_Rect hcolor_rect3 = {(640 - 500) / 2, 480, 500, 60};
const SDL_Rect hcolor_rect4 = {(640 - 500) / 2, 630, 500, 60};

#endif //CPADROL_CONSTS_H
