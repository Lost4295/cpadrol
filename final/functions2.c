#include "headers/include.h"
#include "headers/audio.h"
#include "headers/consts.h"
#include "headers/controller.h"
#include "headers/files.h"
#include "headers/game.h"
#include "headers/global_state.h"
#include "headers/graphics.h"
#include "headers/menu.h"
#include "headers/network.h"
#include "headers/replay.h"

void append(char *s, char c) {
    int len = strlen(s);
    s[len] = c;
    s[len + 1] = '\0';
}

void pop(char *s) {
    int len = strlen(s);
    if (len > 0) {
        s[len - 1] = '\0';
    } else {
        printf("Cannot suppress : empty !");
    }
}

void *musicFinishedCallback(Global *global) {
    printf("Music finished.\n");
    (global->audio.currentMusic == 6) ? (global->audio.currentMusic = 1) : (global->audio.currentMusic++);
    char text[50];
    char ftext[50];
    strcpy(text, "musicText/musicText");
    char num[2];
    num[0] = global->audio.currentMusic + '0';
    num[1] = '\0';
    strcat(text, num);
    strcat(text, ".mp3");
    printf("%s\n", text);
    strcpy(ftext, "Music:");
    strcat(ftext, text);
    replacer(MUSIC, ftext);
    replacer(LOOP, "All:1");
    if (!global->audio.mute) {
        Mix_PlayMusic(Mix_LoadMUS(text), 0);
    }
    return NULL;
}

void launchMusic(Global *global) {
    if (!global->audio.mute) {
        char path[30];
        char musique[20];
        char num[2];
        num[0] = global->audio.currentMusic + 1 + '0';
        num[1] = '\0';
        strcpy(path, "Music:");
        strcpy(musique, "musicText/musicText");
        strcat(musique, num);
        strcat(musique, ".mp3");
        Mix_HaltMusic();
        Mix_FreeMusic(global->audio.currentMusicMixMusic);
        strcat(path, musique);
        global->audio.currentMusicMixMusic = Mix_LoadMUS(musique);
        if (global->audio.loop == 1) {
            Mix_PlayMusic(global->audio.currentMusicMixMusic, -1);
        } else {
            Mix_HookMusicFinished(musicFinishedCallback(global));
            Mix_PlayMusic(global->audio.currentMusicMixMusic, 0);
        }
        replacer(MUSIC, path);
    }
}

void print_bg(Global *global) {
    SDL_RenderClear(global->app.renderer);
    if (global->game.secret) {
        SDL_Surface *image = IMG_Load("images/image.jpeg");
        SDL_Texture *img_texture = NULL;
        if (!image) {
            printf("Erreur de chargement de l'image : %s", SDL_GetError());
        }
        img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
        SDL_RenderCopy(global->app.renderer, img_texture, NULL, NULL);
    } else {
        if (SDL_SetRenderDrawColor(
                global->app.renderer,
                global->consts.colorR,
                global->consts.colorG,
                global->consts.colorB,
                global->consts.colorA
        ) < 0) {
            printf("Erreur SDL_SetRenderDrawColor : %s", SDL_GetError());
        };
        if (SDL_RenderFillRect(global->app.renderer, NULL) < 0) {
            printf("Erreur SDL_RenderFillRect : %s", SDL_GetError());
        };
    }
}

int init(Global *global) {
    if (0 != SDL_Init(SDL_INIT_EVERYTHING)) {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError());
        return -1;
    }
    if (0 != SDL_CreateWindowAndRenderer(
            global->app.width,
            global->app.height,
            SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE,
            &global->app.window,
            &global->app.renderer)) {
        fprintf(stderr, "Erreur SDL_CreateWindowAndRenderer : %s", SDL_GetError());
        return -1;
    }
    SDL_SetWindowResizable(global->app.window, SDL_TRUE);
    if (TTF_Init() < 0) {
        fprintf(stderr, "Erreur TTF_Init : %s", TTF_GetError());
        return -1;
    }
    if (IMG_Init(IMG_INIT_PNG | IMG_INIT_WEBP) < 0) {
        fprintf(stderr, "Erreur IMG_Init : %s", IMG_GetError());
        return -1;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) < 0) {
        printf("Error initializing SDL_mixer: %s\n", Mix_GetError());
        return false;
    }
    if (SDLNet_Init() < 0) {
        fprintf(stderr, "SDLNet_Init: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }
    global->app.font = TTF_OpenFont("fonts/Roboto.ttf", 32);
    global->app.littleFont = TTF_OpenFont("fonts/Roboto.ttf", 18);
    global->app.titleFont = TTF_OpenFont("fonts/Roboto.ttf", 50);
    if (!global->app.font || !global->app.littleFont || !global->app.titleFont) {
        printf("Error loading backgroundFont: %s\n", TTF_GetError());
        return -1;
    }
    SDL_Surface *image = IMG_Load("images/p.jpg");
    SDL_Texture *img_texture = NULL;
    if (!image) {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
        return -1;
    }
    img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
    SDL_RenderCopy(global->app.renderer, img_texture, NULL, NULL);
    print_main_title(global);
    printText(global->app.littleFont, global->app.renderer,  global->consts.black_color, "Realisé par Tata , Titi et Toto Roger",
              &global->consts.authors,  global->consts.white_color);
    SDL_RenderPresent(global->app.renderer);
    return 0;
}

SDL_Texture *loadImage(const char path[], SDL_Renderer *renderer) {
    SDL_Surface *tmp = NULL;
    SDL_Texture *texture = NULL;
    tmp = SDL_LoadBMP(path);
    if (NULL == tmp) {
        fprintf(stderr, "Erreur SDL_LoadBMP : %s", SDL_GetError());
        return NULL;
    }
    texture = SDL_CreateTextureFromSurface(renderer, tmp);
    SDL_FreeSurface(tmp);
    if (NULL == texture) {
        fprintf(stderr, "Erreur SDL_CreateTextureFromSurface : %s", SDL_GetError());
        return NULL;
    }
    return texture;
}

int setWindowColor(SDL_Renderer *renderer, SDL_Color color) {
    if (SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a) < 0)
        return -1;
    if (SDL_RenderClear(renderer) < 0)
        return -1;
    SDL_RenderFillRect(renderer, NULL);
    SDL_RenderPresent(renderer);
    return 0;
}

void
printText(TTF_Font *font, SDL_Renderer *renderer, SDL_Color color, char *texte, SDL_Rect *dest,
          SDL_Color backgroundColor) {
    SDL_Surface *text, *bgtext;

    bgtext = TTF_RenderUTF8_Blended(font, texte, backgroundColor);
    if (!bgtext) {
        printf("Failed to render bgtext: %s\n", TTF_GetError());
        return;
    }
    text = TTF_RenderUTF8_Blended(font, texte, color);
    if (!text) {
        printf("Failed to render text: %s\n", TTF_GetError());
        return;
    }

    SDL_Texture *text_texture, *bgtext_texture;
    SDL_Rect destbg = {0, 0, bgtext->w, bgtext->h};
    SDL_Rect destn = {0, 0, text->w, text->h};
    destn.x = dest->x;
    destn.y = dest->y;
    destbg.x = dest->x + 2;
    destbg.y = dest->y + 2;
    bgtext_texture = SDL_CreateTextureFromSurface(renderer, bgtext);
    text_texture = SDL_CreateTextureFromSurface(renderer, text);
    SDL_RenderCopy(renderer, bgtext_texture, NULL, &destbg);
    SDL_RenderCopy(renderer, text_texture, NULL, &destn);
}

void print_main_title(Global *global) {
    printText(global->app.titleFont, global->app.renderer,  global->consts.black_color, "Puissance 4", &global->consts.title,  global->consts.white_color);
    SDL_RenderPresent(global->app.renderer);
}

void print_menu_opts(Global *global) {
    print_bg(global);
    printText(global->app.titleFont, global->app.renderer,  global->consts.black_color, "Puissance 4", &global->consts.title,  global->consts.white_color);

    SDL_Rect rects[4];
    rects[0].x = 50;
    rects[1].x = 50;
    rects[2].x = 50;
    rects[3].x = 50;
    rects[0].y = 140;
    rects[1].y = 220;
    rects[2].y = 300;
    rects[3].y = 380;
    rects[0].w = 100;
    rects[1].w = 100;
    rects[2].w = 100;
    rects[3].w = 100;
    rects[0].h = 100;
    rects[1].h = 100;
    rects[2].h = 100;
    rects[3].h = 100;

    for (int i = 0; i <= 3; i++) {
        if (global->app.indexSelectedForMenu == i) {
            printText(global->app.font, global->app.renderer, global->consts.yellow_color, global->game.menuOpts[i], &rects[i],
                       global->consts.black_color);
        } else {
            printText(global->app.font, global->app.renderer,  global->consts.white_color, global->game.menuOpts[i], &rects[i],
                       global->consts.black_color);
        }
    }
    SDL_RenderPresent(global->app.renderer);
}

void print_play_opts(Global *global) {
    print_bg(global);
    SDL_Rect rects[5];
    rects[0].x = 50;
    rects[1].x = 50;
    rects[2].x = 50;
    rects[3].x = 50;
    rects[4].x = 50;
    rects[0].y = 140;
    rects[1].y = 220;
    rects[2].y = 300;
    rects[3].y = 380;
    rects[4].y = 460;
    rects[0].w = 100;
    rects[1].w = 100;
    rects[2].w = 100;
    rects[3].w = 100;
    rects[4].w = 100;
    rects[0].h = 100;
    rects[1].h = 100;
    rects[2].h = 100;
    rects[3].h = 100;
    rects[4].h = 100;

    for (int i = 0; i <= 4; i++) {
        if (global->app.indexSelectedForPlayMenu == i) {
            printText(global->app.font, global->app.renderer,  global->consts.yellow_color, global->game.playOpts[i], &rects[i],
                       global->consts.black_color);
        } else {
            printText(global->app.font, global->app.renderer,  global->consts.white_color, global->game.playOpts[i], &rects[i],
                       global->consts.black_color);
        }
    }
    SDL_RenderPresent(global->app.renderer);
}

void print_settings_opts(Global *global) {
    SDL_RenderClear(global->app.renderer);
    SDL_Surface *image = IMG_Load("images/p.jpg");
    SDL_Texture *img_texture = NULL;
    if (!image) {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
    }
    img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
    SDL_RenderCopy(global->app.renderer, img_texture, NULL, NULL);
    SDL_Rect rects[4];
    rects[0].x = 50;
    rects[1].x = 50;
    rects[2].x = 50;
    rects[3].x = 50;
    rects[0].y = 140;
    rects[1].y = 220;
    rects[2].y = 300;
    rects[3].y = 380;
    rects[0].w = 100;
    rects[1].w = 100;
    rects[2].w = 100;
    rects[3].w = 100;
    rects[0].h = 100;
    rects[1].h = 100;
    rects[2].h = 100;
    rects[3].h = 100;

    for (int i = 0; i < 4; i++) {
        if (global->app.indexSelectedForSettings == i) {
            printText(global->app.font, global->app.renderer,  global->consts.yellow_color, global->game.settingsOpts[i], &rects[i],
                       global->consts.black_color);
        } else {
            printText(global->app.font, global->app.renderer,  global->consts.black_color, global->game.settingsOpts[i], &rects[i],
                       global->consts.white_color);
        }
    }
    SDL_RenderPresent(global->app.renderer);
}

void print_pseudo_maker(Global *global, char *texte) {
    SDL_Rect rects[2];
    rects[0].x = 200;
    rects[1].x = 250;
    rects[0].y = 140;
    rects[1].y = 220;
    rects[0].w = 100;
    rects[1].w = 100;
    rects[0].h = 100;
    rects[1].h = 100;
    printText(global->app.font, global->app.renderer,  global->consts.white_color, "Merci d'entrer votre pseudo.", &rects[0],
               global->consts.black_color);
    printText(global->app.font, global->app.renderer,  global->consts.white_color, texte, &rects[1],  global->consts.black_color);
    SDL_RenderPresent(global->app.renderer);
}

void print_ip_renderer(Global *global, char *texte) {
    print_bg(global);
    SDL_Rect rects[2];
    rects[0].x = 200;
    rects[1].x = 250;
    rects[0].y = 140;
    rects[1].y = 220;
    rects[0].w = 100;
    rects[1].w = 100;
    rects[0].h = 100;
    rects[1].h = 100;
    printText(global->app.font, global->app.renderer,  global->consts.white_color, "Merci d'entrer l'ip de l'autre personne.",
              &rects[0],  global->consts.black_color);
    printText(global->app.font, global->app.renderer,  global->consts.white_color, texte, &rects[1],  global->consts.black_color);
    SDL_RenderPresent(global->app.renderer);
}

void loadSounds(Global *global) {
    global->audio.sound1 = Mix_LoadWAV("musicText/n/coin1.wav");
    global->audio.sound2 = Mix_LoadWAV("musicText/n/coin2.wav");
    global->audio.sound3 = Mix_LoadWAV("musicText/n/coin3.wav");
    global->audio.sound4 = Mix_LoadWAV("musicText/n/coin4.wav");
    global->audio.error = Mix_LoadWAV("musicText/n/error.wav");
    global->audio.win = Mix_LoadWAV("musicText/n/muscong.wav");
    global->audio.lose = Mix_LoadWAV("musicText/n/lose.wav");
    if (!global->audio.sound1 || !global->audio.sound2 || !global->audio.sound3 || !global->audio.sound4 ||
        !global->audio.error || !global->audio.win || !global->audio.lose) {
        printf("Error loading sounds: %s\n", Mix_GetError());
    }
}

void get_user_vars(Global *global) {
    global->consts.rect.x = 480;
    global->consts.rect.y = 140;
    global->consts.rect.w = 100;
    global->consts.rect.h = 100;
    FILE *file = fopen("config.txt", "r");
    char line[250];
    char texte[250];
    while (fgets(line, sizeof(line), file) != NULL) {
        char d[] = ":";
        char n[] = "\n";
        char m[] = "musicText/musicText";
        char *p = strtok(line, d);
        if (strcmp(p, "Pseudo") == 0) {
            char *ane;
            p = strtok(NULL, d);
            ane = strtok(p, n);
            global->net.player1ps = malloc(sizeof(char) * strlen(ane) + 1);
            strcpy(global->net.player1ps, ane);
            int len = strlen(ane);
            global->net.player1ps[len] = '\0';
            strcpy(texte, "Bonjour, ");
            strcat(texte, ane);
            strcat(texte, " !");
            if (strcmp(ane, "Toto") == 0) {
                global->consts.flagSecretZacharie = 1;
            } else if (strcmp(ane, "Titi") == 0) {
                global->consts.flagSecretYlan = 1;
            } else if (strcmp(ane, "Tata") == 0) {
                global->consts.flagSecretMathis = 1;
            }
        } else if (strcmp(p, "Music") == 0) {
            p = strtok(NULL, d);
            char *ps = strtok(p, n);
            strcpy(global->ui.path, ps);
            char *a = strtok(ps, m);
            char *nt = strtok(a, ".");
            global->audio.currentMusic = atoi(nt);
        } else if (strcmp(p, "All") == 0) {
            p = strtok(NULL, d);
            char *ps = strtok(p, n);
            global->audio.autoMode = atoi(ps);
            (global->audio.autoMode) ? (global->audio.loop = 0) : (global->audio.loop = 1);
        } else if (strcmp(p, "Mute") == 0) {
            p = strtok(NULL, d);
            char *ps = strtok(p, n);
            global->audio.mute = atoi(ps);
        } else if (strcmp(p, "Red") == 0) {
            p = strtok(NULL, d);
            char *ps = strtok(p, n);
            global->consts.colorR = atoi(ps);
        } else if (strcmp(p, "Green") == 0) {
            p = strtok(NULL, d);
            char *ps = strtok(p, n);
            global->consts.colorG = atoi(ps);
        } else if (strcmp(p, "Blue") == 0) {
            p = strtok(NULL, d);
            char *ps = strtok(p, n);
            global->consts.colorB = atoi(ps);
        } else if (strcmp(p, "Alpha") == 0) {
            p = strtok(NULL, d);
            char *ps = strtok(p, n);
            global->consts.colorA = atoi(ps);
        }
    }
    fclose(file);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Bienvenue !", texte, global->app.window);

    SDL_RenderPresent(global->app.renderer);
}

bool file_exists(const char *filename) {
    return access(filename, 0) == 0;
}

int SDL_RenderFillCircle(Global *global, int x, int y, int radius) {
    int offsetx, offsety, d;
    int status;

    offsetx = 0;
    offsety = radius;
    d = radius - 1;
    status = 0;

    while (offsety >= offsetx) {

        status += SDL_RenderDrawLine(global->app.renderer, x - offsety, y + offsetx,
                                     x + offsety, y + offsetx);
        status += SDL_RenderDrawLine(global->app.renderer, x - offsetx, y + offsety,
                                     x + offsetx, y + offsety);
        status += SDL_RenderDrawLine(global->app.renderer, x - offsetx, y - offsety,
                                     x + offsetx, y - offsety);
        status += SDL_RenderDrawLine(global->app.renderer, x - offsety, y - offsetx,
                                     x + offsety, y - offsetx);

        if (status < 0) {
            status = -1;
            break;
        }

        if (d >= 2 * offsetx) {
            d -= 2 * offsetx + 1;
            offsetx += 1;
        } else if (d < 2 * (radius - offsety)) {
            d += 2 * offsety - 1;
            offsety -= 1;
        } else {
            d += 2 * (offsety - offsetx - 1);
            offsety -= 1;
            offsetx += 1;
        }
    }

    return status;
}

int printChooseArrow(Global *global, int num) {
    SDL_Surface *image = IMG_Load("images/arrow.png");
    SDL_Texture *img_texture = NULL;
    if (!image) {
        printf("Erreur de chargement de l'image : %s\n cwd = %s\n", SDL_GetError(), getcwd(NULL, 0));
    }
    img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
    SDL_Rect rectangle = {num * 50 + 20, 6 * 50 + 20, 50, 50};
    SDL_RenderCopy(global->app.renderer, img_texture, NULL, &rectangle);
    SDL_RenderPresent(global->app.renderer); // HERE
}

int createTableau(Global *global) {
    SDL_Rect multi_rect1[6];
    SDL_Rect multi_rect2[6];
    SDL_Rect multi_rect3[6];
    SDL_Rect multi_rect4[6];
    SDL_Rect multi_rect5[6];
    SDL_Rect multi_rect6[6];
    SDL_Rect multi_rect7[6];
    for (int i = 0; i < 6; i++) {
        multi_rect1[i].w = 50;
        multi_rect1[i].h = 50;
        multi_rect1[i].x = 20;
        multi_rect1[i].y = i * 50 + 20;
    }
    for (int i = 0; i < 6; i++) {
        multi_rect2[i].w = 50;
        multi_rect2[i].h = 50;
        multi_rect2[i].x = 70;
        multi_rect2[i].y = i * 50 + 20;
    }
    for (int i = 0; i < 6; i++) {
        multi_rect3[i].w = 50;
        multi_rect3[i].h = 50;
        multi_rect3[i].x = 120;
        multi_rect3[i].y = i * 50 + 20;
    }
    for (int i = 0; i < 6; i++) {
        multi_rect4[i].w = 50;
        multi_rect4[i].h = 50;
        multi_rect4[i].x = 170;
        multi_rect4[i].y = i * 50 + 20;
    }
    for (int i = 0; i < 6; i++) {
        multi_rect5[i].w = 50;
        multi_rect5[i].h = 50;
        multi_rect5[i].x = 220;
        multi_rect5[i].y = i * 50 + 20;
    }
    for (int i = 0; i < 6; i++) {
        multi_rect6[i].w = 50;
        multi_rect6[i].h = 50;
        multi_rect6[i].x = 270;
        multi_rect6[i].y = i * 50 + 20;
    }
    for (int i = 0; i < 6; i++) {
        multi_rect7[i].w = 50;
        multi_rect7[i].h = 50;
        multi_rect7[i].x = 320;
        multi_rect7[i].y = i * 50 + 20;
    }
    SDL_SetRenderDrawColor(global->app.renderer, 0, 0, 140, 255);
    SDL_RenderFillRects(global->app.renderer, multi_rect1, 6);
    SDL_RenderFillRects(global->app.renderer, multi_rect2, 6);
    SDL_RenderFillRects(global->app.renderer, multi_rect3, 6);
    SDL_RenderFillRects(global->app.renderer, multi_rect4, 6);
    SDL_RenderFillRects(global->app.renderer, multi_rect5, 6);
    SDL_RenderFillRects(global->app.renderer, multi_rect6, 6);
    SDL_RenderFillRects(global->app.renderer, multi_rect7, 6);
    SDL_SetRenderDrawColor(global->app.renderer, 0, 0, 0, 0);
    SDL_RenderDrawLine(global->app.renderer, 20, 20 + 0, 20 + 50 * 7, 20 + 0);
    SDL_RenderDrawLine(global->app.renderer, 20, 20 + 50, 20 + 50 * 7, 20 + 50);
    SDL_RenderDrawLine(global->app.renderer, 20, 20 + 100, 20 + 50 * 7, 20 + 100);
    SDL_RenderDrawLine(global->app.renderer, 20, 20 + 150, 20 + 50 * 7, 20 + 150);
    SDL_RenderDrawLine(global->app.renderer, 20, 20 + 200, 20 + 50 * 7, 20 + 200);
    SDL_RenderDrawLine(global->app.renderer, 20, 20 + 250, 20 + 50 * 7, 20 + 250);
    SDL_RenderDrawLine(global->app.renderer, 20, 20 + 300, 20 + 50 * 7, 20 + 300);
    SDL_RenderDrawLine(global->app.renderer, 0 + 20, 0 + 20, 0 + 20, 20 + 50 * 6);
    SDL_RenderDrawLine(global->app.renderer, 50 + 20, 20, 50 + 20, 20 + 6 * 50);
    SDL_RenderDrawLine(global->app.renderer, 100 + 20, 20, 100 + 20, 20 + 50 * 6);
    SDL_RenderDrawLine(global->app.renderer, 150 + 20, 20, 150 + 20, 20 + 50 * 6);
    SDL_RenderDrawLine(global->app.renderer, 200 + 20, 20, 200 + 20, 20 + 50 * 6);
    SDL_RenderDrawLine(global->app.renderer, 250 + 20, 20, 250 + 20, 20 + 50 * 6);
    SDL_RenderDrawLine(global->app.renderer, 300 + 20, 20, 300 + 20, 20 + 50 * 6);
    SDL_RenderDrawLine(global->app.renderer, 350 + 20, 20, 350 + 20, 20 + 50 * 6);
    SDL_SetRenderDrawColor(global->app.renderer, 0, 0, 0, 0);
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            SDL_RenderFillCircle(global, j * 50 + 45, i * 50 + 45, 20);
        }
    }
    SDL_Delay(10);
}

int InsertCoin(Global *global, int selectedColumn) {
    if (*global->game.pj == 1) {
        SDL_SetRenderDrawColor(global->app.renderer, 255, 0, 0, 255);
    } else if (*global->game.pj == 2) {
        SDL_SetRenderDrawColor(global->app.renderer, 255, 255, 0, 255);
    }
    if (global->game.tableau[0][selectedColumn] != 0) {
        SDL_Rect recter;
        recter.x = 400;
        recter.y = 50;
        printText(global->app.font, global->app.renderer,  global->consts.red_color, "Colonne pleine !", &recter,  global->consts.black_color);
        if (!global->audio.mute) {
            Mix_PlayChannel(-1, global->audio.error, 0);
        }
        return -1;
    }
    int i;
    for (i = 5; i >= 0; i--) {
        if (global->game.tableau[i][selectedColumn] == 0) {
            global->game.tableau[i][selectedColumn] = *global->game.pj;
            if (!global->audio.mute) {
                global->audio.actsound = chooseRandSound(global);
                Mix_PlayChannel(-1, global->audio.actsound, 0);
            }
            SDL_RenderFillCircle(global, selectedColumn * 50 + 45, i * 50 + 45, 20);
            checkSecretPions(i, selectedColumn, global);
            break;
        }
    }
    if (global->game.replayFile != NULL) {
        fprintf(global->game.replayFile, "%d %d\n", global->game.joueur, selectedColumn + 1);
    }
    verifyWin(global);
    (*global->game.pj == 1) ? (*global->game.pj = 2) : (*global->game.pj = 1);
    print_turn(global);
    return 0;
}

void checkSecretPions(int i, int j, Global *global) {
    SDL_Rect rct = {j * 50 + 28, i * 50 + 28, 35, 35};
    if ((global->consts.flagSecretYlan && global->game.tableau[i][j] == 1) ||
        (global->consts.flagSecretYlan && global->game.tableau[i][j] == 3) ||
        ((global->net.isClient || global->net.isServer) && (strcmp("Titi", global->net.player2ps) == 0 &&
                                                            (global->game.tableau[i][j] == 2 ||
                                                             global->game.tableau[i][j] == 4)))) {
        SDL_Surface *image = IMG_Load("images/Titi.png");
        SDL_Texture *img_texture = NULL;
        if (!image) {
            printf("Erreur de chargement de l'image : %s", SDL_GetError());
            return;
        }
        img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
        SDL_RenderCopy(global->app.renderer, img_texture, NULL, &rct);
        SDL_DestroyTexture(img_texture);
        SDL_FreeSurface(image);
    }
    if ((global->consts.flagSecretMathis && global->game.tableau[i][j] == 1) ||
        (global->consts.flagSecretMathis && global->game.tableau[i][j] == 3) ||
        ((global->net.isClient || global->net.isServer) && (strcmp("Tata", global->net.player2ps) == 0 &&
                                                            (global->game.tableau[i][j] == 2 ||
                                                             global->game.tableau[i][j] == 4)))) {
        SDL_Surface *image = IMG_Load("images/Tata.png");
        SDL_Texture *img_texture = NULL;
        if (!image) {
            printf("Erreur de chargement de l'image : %s", SDL_GetError());
            return;
        }

        img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
        SDL_RenderCopy(global->app.renderer, img_texture, NULL, &rct);
        SDL_DestroyTexture(img_texture);
        SDL_FreeSurface(image);
    }
    if ((global->consts.flagSecretZacharie && global->game.tableau[i][j] == 1) ||
        (global->consts.flagSecretZacharie && global->game.tableau[i][j] == 3) ||
        ((global->net.isClient || global->net.isServer) && (strcmp("Toto", global->net.player2ps) == 0 &&
                                                            (global->game.tableau[i][j] == 2 ||
                                                             global->game.tableau[i][j] == 4)))) {
        SDL_Surface *image = IMG_Load("images/Toto.png");
        SDL_Texture *img_texture = NULL;
        if (!image) {
            printf("Erreur de chargement de l'image : %s", SDL_GetError());
            return;
        }
        img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
        SDL_RenderCopy(global->app.renderer, img_texture, NULL, &rct);
        SDL_DestroyTexture(img_texture);
        SDL_FreeSurface(image);
    }
}

void print_turn(Global *global) {
    if (!global->game.ended) {
        SDL_Rect re;
        re.x = 400;
        re.y = 50;
        char *t = "Joueur ";
        char *a = " , à toi de jouer !";
        char n[2];
        n[0] = *global->game.pj + '0';
        n[1] = '\0';
        char turn[50];
        strcpy(turn, t);
        strcat(turn, n);
        strcat(turn, a);
        printText(global->app.littleFont, global->app.renderer,  global->consts.white_color, turn, &re,  global->consts.black_color);
        printChooseArrow(global, global->app.indexSelectedForSelectColumn);
        SDL_Rect re2;
        re.x = 400;
        re.y = 70;
        if ((global->net.isServer && global->game.joueur == 2) || (global->net.isClient && global->game.joueur == 1)) {
            printf("En attente de l'autre joueur...\n");
            printText(global->app.littleFont, global->app.renderer,  global->consts.white_color, "En attente de l'autre joueur...",
                      &re2,  global->consts.black_color);
        }
    }
}

void turnsreplay(char *p, Global *global) {
    int colonne = p[0] - '0';
    printf("\n");
    InsertCoin(global, colonne - 1);
}

void createTab(Global *global) {

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            global->game.tableau[i][j] = 0;
        }
    }
}

void printTab(Global *global) {
    printf("\n");
    printf("\n");
    printf("\n");
    printf("\n");
    printf("\n");
    printf("\n");
    printf("%s ===============================%s\n", BLEU, END);
    printf("%s|   1   2   3   4   5   6   7   |%s\n", BLEU, END);
    for (int i = 0; i < 6; i++) {
        printf("%s| %s", BLEU, END);
        for (int j = 0; j < 7; j++) {
            if (global->game.tableau[i][j] == 1) {
                printf("| %s%c%s ", ROUGE, 48, END);
            } else if (global->game.tableau[i][j] == 2) {
                printf("| %s%c%s ", JAUNE, 48, END);
            } else if (global->game.tableau[i][j] == 3) {
                printf("| %s%c%s ", ROUGEW, 48, END);
            } else if (global->game.tableau[i][j] == 4) {
                printf("| %s%c%s ", JAUNEW, 48, END);
            } else {
                printf("| %s%c%s ", NOIR, 32, END);
            }
        }
        printf("\t\t%s| %s", BLEU, END);
        for (int j = 0; j < 7; j++) {
            if (global->game.tableau[i][j] == 1) {
                printf("| %s[%d][%d]%s ", ROUGE, i, j, END);
            } else if (global->game.tableau[i][j] == 2) {
                printf("| %s[%d][%d]%s ", JAUNE, i, j, END);
            } else if (global->game.tableau[i][j] == 3) {
                printf("| %s[%d][%d]%s ", ROUGEW, i, j, END);
            } else if (global->game.tableau[i][j] == 4) {
                printf("| %s[%d][%d]%s ", JAUNEW, i, j, END);
            } else {
                printf("| %s[%d][%d]%s ", NOIR, i, j, END);
            }
        }
        printf("|\t%s|%s\n", BLEU, END);
    }
    printf("%s ===============================%s\n", BLEU, END);
}

int loadTableau(Global *global) {
    SDL_SetRenderDrawColor(global->app.renderer, 147, 172, 234, 145);
    SDL_RenderFillRect(global->app.renderer, NULL);
    createTableau(global);
    SDL_Delay(10);

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            if (global->game.tableau[i][j] == 1 || global->game.tableau[i][j] == 3) {
                SDL_SetRenderDrawColor(global->app.renderer, 255, 0, 0, 255);
            } else if (global->game.tableau[i][j] == 2 || global->game.tableau[i][j] == 4) {
                SDL_SetRenderDrawColor(global->app.renderer, 255, 255, 0, 255);
            } else {
                SDL_SetRenderDrawColor(global->app.renderer, 0, 0, 0, 0);
            }
            SDL_RenderFillCircle(global, j * 50 + 45, i * 50 + 45, 20);

            checkSecretPions(i, j, global);
        }
    }
    SDL_Delay(10);
    SDL_RenderPresent(global->app.renderer); // HERE
}

void verifyWin(Global *global) {
    checkLines(global);
    checkColumns(global);
    checkDiagonals(global);
    checkNull(global);
}

void checkNull(Global *global) {
    if (global->game.tableau[0][0] && global->game.tableau[0][1] && global->game.tableau[0][2] &&
        global->game.tableau[0][3] && global->game.tableau[0][4] && global->game.tableau[0][5] &&
        global->game.tableau[0][6]) {
        return endgame(-1, 0, global);
    }
}

void checkLines(Global *global) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            if (global->game.tableau[i][j] == global->game.tableau[i][j + 1] &&
                global->game.tableau[i][j] == global->game.tableau[i][j + 2] &&
                global->game.tableau[i][j] == global->game.tableau[i][j + 3] &&
                (global->game.tableau[i][j] == 1 || global->game.tableau[i][j] == 2) && j + 3 < 7) {
                if (global->game.joueur == 1) {
                    global->game.tableau[i][j] = 3;
                    global->game.tableau[i][j + 1] = 3;
                    global->game.tableau[i][j + 2] = 3;
                    global->game.tableau[i][j + 3] = 3;
                } else {
                    global->game.tableau[i][j] = 4;
                    global->game.tableau[i][j + 1] = 4;
                    global->game.tableau[i][j + 2] = 4;
                    global->game.tableau[i][j + 3] = 4;
                }
                return endgame((global->game.joueur == 1) ? global->game.joueur : 2, 1, global);
            }
        }
    }
}

void checkColumns(Global *global) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            if (global->game.tableau[i][j] == global->game.tableau[i + 1][j] &&
                global->game.tableau[i][j] == global->game.tableau[i + 2][j] &&
                global->game.tableau[i][j] == global->game.tableau[i + 3][j] &&
                (global->game.tableau[i][j] == 1 || global->game.tableau[i][j] == 2) && i + 3 < 7) {
                if (global->game.joueur == 1) {
                    global->game.tableau[i][j] = 3;
                    global->game.tableau[i + 1][j] = 3;
                    global->game.tableau[i + 2][j] = 3;
                    global->game.tableau[i + 3][j] = 3;
                } else {
                    global->game.tableau[i][j] = 4;
                    global->game.tableau[i + 1][j] = 4;
                    global->game.tableau[i + 2][j] = 4;
                    global->game.tableau[i + 3][j] = 4;
                }
                return endgame((global->game.joueur == 1) ? global->game.joueur : 2, 1, global);
            }
        }
    }
}

void checkDiagonals(Global *global) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            if (global->game.tableau[i][j] == global->game.tableau[i + 1][j + 1] &&
                global->game.tableau[i][j] == global->game.tableau[i + 2][j + 2] &&
                global->game.tableau[i][j] == global->game.tableau[i + 3][j + 3] &&
                (global->game.tableau[i][j] == 1 || global->game.tableau[i][j] == 2) && i + 3 <= 5 && j + 3 <= 6) {
                if (global->game.joueur == 1) {
                    global->game.tableau[i][j] = 3;
                    global->game.tableau[i + 1][j + 1] = 3;
                    global->game.tableau[i + 2][j + 2] = 3;
                    global->game.tableau[i + 3][j + 3] = 3;
                } else {
                    global->game.tableau[i][j] = 4;
                    global->game.tableau[i + 1][j + 1] = 4;
                    global->game.tableau[i + 2][j + 2] = 4;
                    global->game.tableau[i + 3][j + 3] = 4;
                }
                return endgame((global->game.joueur == 1) ? global->game.joueur : 2, 1, global);
            } else if (global->game.tableau[i][j] == global->game.tableau[i + 1][j - 1] &&
                       global->game.tableau[i][j] == global->game.tableau[i + 2][j - 2] &&
                       global->game.tableau[i][j] == global->game.tableau[i + 3][j - 3] &&
                       (global->game.tableau[i][j] == 1 || global->game.tableau[i][j] == 2) && i + 3 <= 5 &&
                       j - 3 >= 0) {
                if (global->game.joueur == 1) {
                    global->game.tableau[i][j] = 3;
                    global->game.tableau[i + 1][j - 1] = 3;
                    global->game.tableau[i + 2][j - 2] = 3;
                    global->game.tableau[i + 3][j - 3] = 3;
                } else {
                    global->game.tableau[i][j] = 4;
                    global->game.tableau[i + 1][j - 1] = 4;
                    global->game.tableau[i + 2][j - 2] = 4;
                    global->game.tableau[i + 3][j - 3] = 4;
                }
                return endgame((global->game.joueur == 1) ? global->game.joueur : 2, 1, global);
            }
        }
    }
}

void endgame(int joueurGagnant, int result, Global *global) {
    printTab(global);
    loadTableau(global);
    SDL_Delay(100);
    if (result == 0) {
        char *egal = "Aucun joueur n'a réussi a aligner 4 pions. C'est une égalité !";
        Mix_PlayChannel(-1, global->audio.lose, 0);
        printText(global->app.font, global->app.renderer,  global->consts.white_color, egal, &global->consts.authors,  global->consts.black_color);
        printf("%s\n", egal);
    } else if (result == 1) {
        char *t = "Le joueur ";
        char *a = " gagne la partie !";
        char n[2];
        n[0] = *global->game.pj + '0';
        n[1] = '\0';
        char wj[70];
        strcpy(wj, t);
        strcat(wj, n);
        strcat(wj, a);
        printText(global->app.font, global->app.renderer,  global->consts.white_color, wj, &global->consts.authors,  global->consts.black_color);
        printf("%d gagne la partie !\n", joueurGagnant);
        Mix_PlayChannel(-1, global->audio.win, 0);
    }
    if (global->net.isServer && global->game.joueur == 1 || global->net.isClient && global->game.joueur == 2) {
        Mix_PlayChannel(-1, global->audio.win, 0);
        printText(global->app.font, global->app.renderer,  global->consts.white_color, "Félicitations !", &global->consts.fin,  global->consts.black_color);
    } else if (global->net.isServer && global->game.joueur == 2 || global->net.isClient && global->game.joueur == 1) {
        Mix_PlayChannel(-1, global->audio.lose, 0);
        printText(global->app.font, global->app.renderer,  global->consts.white_color, "Dommage !", &global->consts.fin,  global->consts.black_color);
    }
    global->game.ended = true;
}

void printFileProperties(struct stat stats) {
    struct tm dt;
    // File permissions
    printf("\nFile access: ");
    if (stats.st_mode & R_OK)
        printf("read ");
    if (stats.st_mode & W_OK)
        printf("write ");
    if (stats.st_mode & X_OK)
        printf("execute");

    // File size
    printf("\nFile size: %ld", stats.st_size);

    // Get file creation time in seconds and
    // convert seconds to date and time format
    dt = *(gmtime(&stats.st_ctime));
    printf("\nCreated on: %d-%d-%d %d:%d:%d", dt.tm_mday, dt.tm_mon, dt.tm_year + 1900,
           dt.tm_hour, dt.tm_min, dt.tm_sec);

    // File modification time
    dt = *(gmtime(&stats.st_mtime));
    printf("\nModified on: %d-%d-%d %d:%d:%d", dt.tm_mday, dt.tm_mon, dt.tm_year + 1900,
           dt.tm_hour, dt.tm_min, dt.tm_sec);
}

const char *get_ip() {
#ifdef __unix__
    // Read out "hostname -I" command output
    FILE *fd = popen("hostname -I", "r");
    if (fd == NULL)
    {
        fprintf(stderr, "Could not open pipe.\n");
        return NULL;
    }
    // Put output into a string (static memory)
    static char buffer[IP_BUFFER_LEN];
    fgets(buffer, IP_BUFFER_LEN, fd);

    // Only keep the first ip.
    for (int i = 0; i < IP_BUFFER_LEN; ++i)
    {
        if (buffer[i] == ' ')
        {
            buffer[i] = '\0';
            break;
        }
    }

    char *ret = malloc(strlen(buffer) + 1);
    memcpy(ret, buffer, strlen(buffer));
    ret[strlen(buffer)] = '\0';
    printf("%s\n", ret);
    return ret;

#else

    struct in_addr addr;
    struct hostent *localhost;
    int ret = -1;
    char localname[1000] = {0};

    // Demarrer les services de reseau
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    // Recuperer le nom du PC local
    ret = gethostname(&(localname[0]), 999);

    printf("Host : %s (%d)\n", localname, ret);

    // Recuperer une structure decrivant un hote a partir de son nom
    localhost = gethostbyname(&(localname[0]));

    // Extraire l'adresse (on suppose qu'elle est de type IPv4)
    addr = *((struct in_addr *) localhost->h_addr_list[0]);

    // Affichage
    printf("IP = %s\n", inet_ntoa(addr));
    return inet_ntoa(addr);
#endif
}

int printreplayfiles(Global *global) {

    struct stat stats;
    DIR *d;
    struct dirent *dir;
    int cpt = 1, i = 0;
    d = opendir("replays");
    if (d) {
        while ((dir = readdir(d)) != NULL) {
#ifdef _DIRENT_HAVE_D_TYPE
            if (dir->d_type == DT_REG)
            {
                cpt++;
            }
#else
            if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0) {
                continue;
            }
            char p[] = ".";
            char *test = strtok(dir->d_name, p);
            test = strtok(NULL, p);
            printf("test = %s\n", test);
            if ((strcmp(test, "txt")) == 0) {
                cpt++;
            } else {
                printf("Erreur de chargement des replays : %s\n cwd = %s\n", SDL_GetError(), getcwd(NULL, 0));
            }
#endif
        }
        closedir(d);
    }
    printf("cpt= %d\n", cpt);
    chdir("replays");
    SDL_Rect rects[cpt];
    for (int j = 0; j < cpt; j++) {
        if (cpt <= 10) {
            rects[j].x = global->app.width / 2;
            rects[j].y = global->app.height / cpt * (j + 1);
            rects[j].h = 100;
            rects[j].w = 100;
        } else {
            if (j < 10) {
                rects[j].x = global->app.width / 4 - 50;
                rects[j].y = global->app.height / cpt * (j + 1) + 20;
                rects[j].h = 100;
                rects[j].w = 100;
            } else {
                rects[j].x = global->app.width / 4 * 3 - 50;
                rects[j].y = global->app.height / (cpt % 10) * (j % 10 + 1);
                rects[j].h = 100;
                rects[j].w = 100;
            }
        }
    }
    d = opendir(".");
    if (d) {
        while ((dir = readdir(d)) != NULL) {
#ifdef _DIRENT_HAVE_D_TYPE
            if (dir->d_type == DT_REG)
            {
                printText(global->app.font, global->app.renderer,  global->consts.white_color, dir->d_name, &rects[i],  global->consts.black_color);
                i++;
            }
#else
            if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0) {
                continue;
            }
            char p[] = ".";
            char *test = strtok(dir->d_name, p);
            test = strtok(NULL, p);
            printf("test = %s\n", test);
            if ((strcmp(test, "txt")) == 0) {
                printText(global->app.font, global->app.renderer,  global->consts.white_color, dir->d_name, &rects[i],  global->consts.black_color);
                i++;
            }
#endif
        }
        closedir(d);
    }
    chdir("../");
    return cpt;
}

int printmusicfiles(Global *global, int num) {
    print_bg(global);
    struct stat stats;
    DIR *d;
    struct dirent *dir;
    int cpt = 1, i = 0;
    d = opendir("musicText");
    if (d) {
        while ((dir = readdir(d)) != NULL) {
#ifdef _DIRENT_HAVE_D_TYPE
            if (dir->d_type == DT_REG)
            {
                cpt++;
            }
#else
            if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0) {
                continue;
            }
            if (d->dd_name != NULL) {
                cpt++;
            }
#endif
        }
        closedir(d);
    }
    printf("cpt= %d\n", cpt);
    chdir("musicText");
    SDL_Rect rects[cpt];
    for (int j = 0; j < cpt; j++) {
        rects[j].x = global->app.width / 3;
        rects[j].y = global->app.height / cpt * (j + 1);
        rects[j].h = 100;
        rects[j].w = 100;
    }
    d = opendir(".");
    if (d) {
        if (d) {
            while ((dir = readdir(d)) != NULL) {
#ifdef _DIRENT_HAVE_D_TYPE
                if (dir->d_type == DT_REG)
                {
                    char textmus[25];
                    char numt = i + 1 + '0';
                    strcpy(textmus, "Musique ");
                    strcat(textmus, &numt);
                    textmus[9] = '\0';
                    if (i == indexSelectedForMenu)
                    {
                        printText(font, renderer,  global->consts.yellow_color, textmus, &rects[i],  global->consts.black_color);
                        printf(" actual : %d = %s\n", i, dir->d_name);
                    }
                    else
                    {
                        printText(font, renderer,  global->consts.white_color, textmus, &rects[i],  global->consts.black_color);
                    }
                    printf("%d = %s\n", i, dir->d_name);
                    i++;
                }
#else
                if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0) {
                    continue;
                }
                if (dir->d_name != NULL) {
                    char textmus[10];
                    char numt = i + 1 + '0';
                    strcpy(&textmus, "Musique ");
                    textmus[8] = numt;
                    printf("textmus = %s\n", textmus);
                    textmus[9] = '\0';
                    printf("dir->d_name = %s\n", dir->d_name);
                    if (i == num) {
                        printText(global->app.font, global->app.renderer,  global->consts.yellow_color, textmus, &rects[i],
                                   global->consts.black_color);
                        printf(" actual : %d = %s\n", i, dir->d_name);
                    } else {
                        printText(global->app.font, global->app.renderer,  global->consts.white_color, textmus, &rects[i],  global->consts.black_color);
                    }
                    printf("%d = %s\n", i, dir->d_name);
                    i++;
                }
#endif
            }
            closedir(d);
        }
    }
    chdir("../");
    print_music_title(global);
    return cpt;
}

void print_music_title(Global *global) {
    SDL_Rect rects;
    rects.x = 0;
    rects.y = 20;
    rects.w = 100;
    rects.h = 100;
    printText(global->app.font, global->app.renderer,  global->consts.white_color, "Choisissez une musique à lancer.", &rects,
               global->consts.black_color);
    global->consts.rect.x = 600;
    global->consts.rect.y = 120;
    global->consts.rect.w = 100;
    global->consts.rect.h = 100;
    SDL_Rect rect2;
    rect2.x = 600;
    rect2.y = 200;
    rect2.w = 100;
    rect2.h = 100;
    if (global->audio.loop) {
        printText(global->app.font, global->app.renderer,  global->consts.yellow_color, global->consts.loopText, &global->consts.rect,  global->consts.black_color);
    } else {
        printText(global->app.font, global->app.renderer,  global->consts.white_color, global->consts.loopText, &global->consts.rect,  global->consts.black_color);
    }
    if (global->audio.autoMode) {
        printText(global->app.font, global->app.renderer,  global->consts.yellow_color, global->consts.autooText, &rect2,  global->consts.black_color);
    } else {
        printText(global->app.font, global->app.renderer,  global->consts.white_color, global->consts.autooText, &rect2,  global->consts.black_color);
    }
    SDL_RenderPresent(global->app.renderer);
}

void print_replay_title(Global *global) {
    SDL_Rect rects;
    rects.x = 0;
    rects.y = 20;
    rects.w = 100;
    rects.h = 100;
    printText(global->app.font, global->app.renderer,  global->consts.white_color, "Choisissez un replayText à jouer.", &rects,
               global->consts.black_color);
    SDL_RenderPresent(global->app.renderer);
}

void print_files(Global *global, int num, int maxfiles) {
    SDL_RenderClear(global->app.renderer);
    SDL_Surface *image = IMG_Load("images/p.jpg");
    SDL_Texture *img_texture = NULL;
    if (!image) {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
    }
    img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
    SDL_RenderCopy(global->app.renderer, img_texture, NULL, NULL);
    print_replay_title(global);

    struct stat stats;
    DIR *d;
    struct dirent *dir;
    SDL_Rect rects[maxfiles];
    int i = 0;
    for (int j = 0; j < maxfiles; j++) {
        if (maxfiles <= 10) {
            rects[j].x = global->app.width / 2;
            rects[j].y = global->app.height / maxfiles * (j + 1);
            rects[j].h = 100;
            rects[j].w = 100;
        } else {
            if (j < 10) {
                rects[j].x = global->app.width / 4 - 50;
                rects[j].y = global->app.height / maxfiles * (j + 1) + 20;
                rects[j].h = 100;
                rects[j].w = 100;
            } else {
                rects[j].x = global->app.width / 4 * 3 - 50;
                rects[j].y = global->app.height / (maxfiles % 10) * (j % 10 + 1);
                rects[j].h = 100;
                rects[j].w = 100;
            }
        }
    }
    d = opendir("replays");
    if (d) {
        while ((dir = readdir(d)) != NULL) {
#ifdef _DIRENT_HAVE_D_TYPE
            if (dir->d_type == DT_REG)
            {
                if (i == indexSelectedForMenu)
                {
                    printText(global->app.font, global->app.renderer,  global->consts.yellow_color, dir->d_name, &rects[i],  global->consts.black_color);
                    printf(" actual : %d = %s\n", i, dir->d_name);
                }
                else
                {
                    printText(global->app.font, global->app.renderer,  global->consts.white_color, dir->d_name, &rects[i],  global->consts.black_color);
                }
                printf("%d = %s\n", i, dir->d_name);
                i++;
            }
#else

            if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0) {
                continue;
            }
            if (d->dd_name != NULL) {
                if (i == num) {
                    printText(global->app.font, global->app.renderer,  global->consts.yellow_color, dir->d_name, &rects[i],
                               global->consts.black_color);
                    printf(" actual : %d = %s\n", i, dir->d_name);
                } else {
                    printText(global->app.font, global->app.renderer,  global->consts.white_color, dir->d_name, &rects[i],  global->consts.black_color);
                }
                printf("%d = %s\n", i, dir->d_name);
                i++;
            }
#endif
        }
        closedir(d);
    }
    SDL_RenderPresent(global->app.renderer);
}

void replayGame(Global *global) {
    struct stat stats;
    DIR *d;
    FILE *f;
    struct dirent *dir;
    int i = 0;
    d = opendir("replays");
    if (d) {
        while ((dir = readdir(d)) != NULL) {
#ifdef _DIRENT_HAVE_D_TYPE
            if (dir->d_type == DT_REG)
            {
                if (i == global->game.indexSelectedForReplayFile)
                {
                    char filename[100];
                    strcpy(filename, "replays/");
                    strcat(filename, dir->d_name);
                    f = fopen(filename, "r");
                    if (f == NULL)
                    {
                        printf("Failed to open the file.\nTried to open : %s\n", filename);
                        return;
                    }
                    printf("File %s opened successfully.\n", dir->d_name);
                    int choice;
                    int animation;

                    const SDL_MessageBoxButtonData buttons[] = {
                        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Oui"},
                        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Non"},
                    };

                    char *msg = "Voulez-vous avoir des animations ? \n(Attention ! Cette action n'aura aucun effet.) ";
                    const SDL_MessageBoxData messageBoxData = {
                        SDL_MESSAGEBOX_INFORMATION, /* .flags */
                        NULL,                       /* .window */
                        "Animation",                /* .title */
                        msg,                        /* message */
                        SDL_arraysize(buttons),     /* .numbuttons */
                        buttons,                    /* .buttons */
                        NULL};
                    printf("Do you want to have animations ?\n");
                    printf("1. Yes\n");
                    printf("2. No\n");
                    if (SDL_ShowMessageBox(&messageBoxData, &choice) < 0)
                    {
                        SDL_Log("error displaying message box");
                        return;
                    }
                    if (choice == -1)
                    {
                        SDL_Log("no selection");
                    }
                    else
                    {
                        SDL_Log("selection was %s (%d)", buttons[choice].text, choice);
                    }
                    if (choice == 1)
                    {
                        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Animations", "Animations activées.", NULL);
                        printf("Animations activated.\n");
                        animation = 1;
                    }
                    else
                    {
                        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Animations", "Animations désactivées.", NULL);
                        printf("Animations desactivated.\n");
                        animation = 0;
                    }
                    char *msg2 = "Voulez vous appuyer sur entrée pour faire avancer la partie ?";
                    const SDL_MessageBoxData messageBoxData2 = {
                        SDL_MESSAGEBOX_INFORMATION, /* .flags */
                        NULL,                       /* .window */
                        "Avancée de jeu manuel",    /* .title */
                        msg2,                       /* message */
                        SDL_arraysize(buttons),     /* .numbuttons */
                        buttons,                    /* .buttons */
                        NULL};
                    printf("Do you want to press to make the game advance ?\n");
                    printf("1. Yes\n");
                    printf("2. No\n");
                    if (SDL_ShowMessageBox(&messageBoxData2, &choice) < 0)
                    {
                        SDL_Log("error displaying message box");
                        return;
                    }
                    if (choice == -1)
                    {
                        SDL_Log("no selection");
                    }
                    else
                    {
                        SDL_Log("selection was %s (%d)", buttons[choice].text, choice);
                    }
                    if (choice == 1)
                    {
                        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Avancée de jeu manuel", "Avancée de jeu manuel activée.\n Appuyez sur entrée pour faire avancer la partie.", NULL);
                        printf("Press enter to make the game advance.\n");
                        global->ui.adv = true;
                    }
                    else
                    {
                        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Avancée de jeu manuel", "Le jeu va avancer automatiquement.", NULL);
                        printf("The game will advance automatically.\n");
                    }
                    char line[250];
                    int lcount = 1;
                    while (fgets(line, sizeof(line), f) != NULL)
                    {
                        if (global->game.ended)
                        {
                            break;
                        }
                        if (lcount == 1)
                        {
                            SDL_Rect re;
                            re.x = 400;
                            re.y = 50;
                            SDL_Rect re2;
                            re2.x = 400;
                            re2.y = 100;
                            SDL_Rect re3;
                            re3.x = 400;
                            re3.y = 150;
                            char d[] = "-";
                            char *p = strtok(line, d);
                            printf("Player 1: %s\n", p);
                            printText(global->app.font, global->app.renderer,  global->consts.red_color, p, &re,  global->consts.black_color);
                            printText(global->app.font, global->app.renderer,  global->consts.white_color, "vs", &re2,  global->consts.black_color);
                            p = strtok(NULL, d);
                            printf("Player 2: %s\n", p);
                            printText(global->app.font, global->app.renderer,  global->consts.yellow_color, p, &re3,  global->consts.black_color);
                            lcount++;
                            SDL_RenderPresent(global->app.renderer);
                            SDL_Delay(3000);
                            continue;
                        }
                        else
                        {
                            printf("---------------------------------\nLigne %d : %s\n\n", lcount, line);
                            lcount++;
                            char d[] = " ";
                            char *p = strtok(line, d);
                            bool jorc = true;
                            while (p != NULL)
                            {
                                jorc = !jorc;
                                if (jorc)
                                {
                                    printf("fait le Coup %s. \n", p);
                                    turnsreplay(p, global);
                                    if (global->ui.adv)
                                    {
                                        printf("Press enter to continue.\n");
                                        getchar(); // TODO à retirer de toute urgence !
                                    }
                                    else
                                    {
                                        SDL_Delay(500);
                                    }
                                }
                                else
                                {
                                    printTab(global);
                                    loadTableau(global);
                                    printf("Joueur %s ", p);
                                }
                                p = strtok(NULL, d);
                            }
                        }
                    }
                    if (!global->game.ended)
                    {
                        char *wj = "The game is not finished.";
                        char *wj2 = "There is no winner : the file you have given is not a valid replay.";
                        printText(global->app.littleFont, global->app.renderer,  global->consts.white_color, wj, &global->consts.authors,  global->consts.black_color);
                        SDL_Rect authors2;
                        authors2.x = authors.x;
                        authors2.y = authors.y + 50;
                        authors2.w = 0;
                        authors2.h = 0;
                        printText(global->app.littleFont, global->app.renderer,  global->consts.white_color, wj2, &authors2,  global->consts.black_color);
                        printf("%s\n", wj);
                        printf("%s\n", wj2);
                        SDL_RenderPresent(global->app.renderer);
                    }
                    fclose(f);
                }
                i++;
            }
#else
            struct stat path_stat;
            stat(global->ui.path, &path_stat);
            if (S_ISREG(path_stat.st_mode)) {
                {
                    if (i == global->app.indexSelectedForReplayFile) {
                        char filename[100];
                        strcpy(filename, "replays/");
                        strcat(filename, dir->d_name);
                        f = fopen(filename, "r");
                        if (f == NULL) {
                            printf("Failed to open the file.\nTried to open : %s\n", filename);
                            return;
                        }
                        printf("File %s opened successfully.\n", dir->d_name);
                        int choice;
                        int animation;

                        const SDL_MessageBoxButtonData buttons[] = {
                                {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Oui"},
                                {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Non"},
                        };

                        char *msg = "Voulez-vous avoir des animations ? \n(Attention ! Cette action n'aura aucun effet.) ";
                        const SDL_MessageBoxData messageBoxData = {
                                SDL_MESSAGEBOX_INFORMATION, /* .flags */
                                NULL,                       /* .window */
                                "Animation",                /* .title */
                                msg,                        /* message */
                                SDL_arraysize(buttons),     /* .numbuttons */
                                buttons,                    /* .buttons */
                                NULL};
                        printf("Do you want to have animations ?\n");
                        printf("1. Yes\n");
                        printf("2. No\n");
                        if (SDL_ShowMessageBox(&messageBoxData, &choice) < 0) {
                            SDL_Log("error displaying message box");
                            return;
                        }
                        if (choice == -1) {
                            SDL_Log("no selection");
                        } else {
                            SDL_Log("selection was %s (%d)", buttons[choice].text, choice);
                        }
                        if (choice == 1) {
                            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Animations", "Animations activées.",
                                                     NULL);
                            printf("Animations activated.\n");
                            animation = 1;
                        } else {
                            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Animations",
                                                     "Animations désactivées.", NULL);
                            printf("Animations desactivated.\n");
                            animation = 0;
                        }
                        char *msg2 = "Voulez vous appuyer sur entrée pour faire avancer la partie ?";
                        const SDL_MessageBoxData messageBoxData2 = {
                                SDL_MESSAGEBOX_INFORMATION, /* .flags */
                                NULL,                       /* .window */
                                "Avancée de jeu manuel",    /* .title */
                                msg2,                       /* message */
                                SDL_arraysize(buttons),     /* .numbuttons */
                                buttons,                    /* .buttons */
                                NULL};
                        printf("Do you want to press to make the game advance ?\n");
                        printf("1. Yes\n");
                        printf("2. No\n");
                        if (SDL_ShowMessageBox(&messageBoxData2, &choice) < 0) {
                            SDL_Log("error displaying message box");
                            return;
                        }
                        if (choice == -1) {
                            SDL_Log("no selection");
                        } else {
                            SDL_Log("selection was %s (%d)", buttons[choice].text, choice);
                        }
                        if (choice == 1) {
                            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Avancée de jeu manuel",
                                                     "Avancée de jeu manuel activée.\n Appuyez sur entrée pour faire avancer la partie.",
                                                     NULL);
                            printf("Press enter to make the game advance.\n");
                            global->ui.adv = true;
                        } else {
                            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Avancée de jeu manuel",
                                                     "Le jeu va avancer automatiquement.", NULL);
                            printf("The game will advance automatically.\n");
                        }
                        char line[250];
                        int lcount = 1;
                        while (fgets(line, sizeof(line), f) != NULL) {
                            if (global->game.ended) {
                                break;
                            }
                            if (lcount == 1) {
                                SDL_Rect re;
                                re.x = 400;
                                re.y = 50;
                                SDL_Rect re2;
                                re2.x = 400;
                                re2.y = 100;
                                SDL_Rect re3;
                                re3.x = 400;
                                re3.y = 150;
                                char d[] = "-";
                                char *p = strtok(line, d);
                                printf("Player 1: %s\n", p);
                                printText(global->app.font, global->app.renderer,  global->consts.red_color, p, &re,  global->consts.black_color);
                                printText(global->app.font, global->app.renderer,  global->consts.white_color, "vs", &re2,  global->consts.black_color);
                                p = strtok(NULL, d);
                                printf("Player 2: %s\n", p);
                                printText(global->app.font, global->app.renderer,  global->consts.yellow_color, p, &re3,  global->consts.black_color);
                                lcount++;
                                SDL_RenderPresent(global->app.renderer);
                                SDL_Delay(3000);
                                continue;
                            } else {
                                printf("---------------------------------\nLigne %d : %s\n\n", lcount, line);
                                lcount++;
                                char d[] = " ";
                                char *p = strtok(line, d);
                                bool jorc = true;
                                while (p != NULL) {
                                    jorc = !jorc;
                                    if (jorc) {
                                        printf("fait le Coup %s. \n", p);
                                        turnsreplay(p, global);
                                        if (global->ui.adv) {
                                            printf("Press enter to continue.\n");
                                            getchar(); // TODO à retirer de toute urgence !
                                        } else {
                                            SDL_Delay(500);
                                        }
                                    } else {
                                        printTab(global);
                                        loadTableau(global);
                                        printf("Joueur %s ", p);
                                    }
                                    p = strtok(NULL, d);
                                }
                            }
                        }
                        if (!global->game.ended) {
                            char *wj = "The game is not finished.";
                            char *wj2 = "There is no winner : the file you have given is not a valid replayText.";
                            printText(global->app.littleFont, global->app.renderer,  global->consts.white_color, wj, &global->consts.authors,
                                       global->consts.black_color);
                            SDL_Rect authors2;
                            authors2.x = global->consts.authors.x;
                            authors2.y = global->consts.authors.y + 50;
                            authors2.w = 0;
                            authors2.h = 0;
                            printText(global->app.littleFont, global->app.renderer,  global->consts.white_color, wj2, &authors2,
                                       global->consts.black_color);
                            printf("%s\n", wj);
                            printf("%s\n", wj2);
                            SDL_RenderPresent(global->app.renderer);
                        }
                        fclose(f);
                    }
                    i++;
                }
            }
#endif
        }
        closedir(d);
    }
}

int replacer(int line, char *wrline) {
    /* File pointer to hold reference of input file */
    FILE *fPtr;
    FILE *fTemp;
    char buffer[BUFFER_SIZE];
    char printline[BUFFER_SIZE];
    char newline[BUFFER_SIZE];
    int count;

    strcpy(printline, wrline);
    strcpy(newline, printline);
    strcat(newline, "\n");
    /*  Open all required files */
    fTemp = fopen("replace.tmp", "w");
    usleep(50);
    fPtr = fopen("config.txt", "r");
    /* fopen() return NULL if unable to open file in given mode. */
    if (fPtr == NULL) {
        /* Unable to open file hence exit */
        printf("\nUnable to open file conf. \n");
        printf("Please check whether file exists and you have read/write privilege.\n");
        exit(EXIT_SUCCESS);
    }
    if (fTemp == NULL) {
        /* Unable to open file hence exit */
        printf("\nUnable to open file temp. \n");
        printf("Please check whether file exists and you have read/write privilege.\n");
        exit(EXIT_SUCCESS);
    }
    /*
     * Read line from source file and write to destination
     * file after replacing given line.
     */
    count = 0;
    while ((fgets(buffer, BUFFER_SIZE, fPtr)) != NULL) {
        count++;
        /* If current line is line to replace */
        if (count == line)
            fputs(newline, fTemp);
        else
            fputs(buffer, fTemp);
    }
    /* Close all files to release resource */
    int ptr = fclose(fPtr);
    int temp = fclose(fTemp);
    if (ptr == 0) {
        printf("Closed successfully");
    } else {
        printf("Unable to close the file. errno = %d\n", errno);
    }
    if (temp == 0) {
        printf("Closed successfully");
    } else {
        printf("Unable to close the file. errno = %d\n", errno);
    }
    /* Delete original source file */
    int rm = remove("config.txt");
    if (rm == 0) {
        printf("Deleted successfully");
    } else {
        printf("Unable to delete the file. errno = %d\n", errno);
    }
    int rm2 = unlink("config.txt");
    if (rm2 == 0) {
        printf("Deleted successfully");
    } else {
        printf("Unable to delete the file. errno = %d\n", errno);
    }
    /* Rename temporary file as original file */
    int rn = rename("replace.tmp", "config.txt");
    if (rn == 0) {
        printf("Renamed successfully");
    } else {
        printf("Unable to rename the file. errno = %d\n", errno);
    }
    printf("\nSuccessfully replaced '%d' line with '%s'.\n", line, printline);
    return 0;
}

int convertValue(int v) {
    return v * 255 / 100;
}

void print_color(Global *global) {
    SDL_SetRenderDrawColor(global->app.renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(global->app.renderer, &global->ui.color_rect);
    SDL_RenderFillRect(global->app.renderer, &global->ui.color_rect2);
    SDL_RenderFillRect(global->app.renderer, &global->ui.color_rect3);
    SDL_RenderFillRect(global->app.renderer, &global->ui.color_rect4);
    SDL_Rect rectt2;
    SDL_Rect rectt3;
    SDL_Rect rectt4;
    global->consts.rectt.x = global->ui.color_rect.x + 520;
    rectt2.x = global->ui.color_rect2.x + 520;
    rectt3.x = global->ui.color_rect3.x + 520;
    rectt4.x = global->ui.color_rect4.x + 520;
    global->consts.rectt.y = global->ui.color_rect.y;
    rectt2.y = global->ui.color_rect2.y;
    rectt3.y = global->ui.color_rect3.y;
    rectt4.y = global->ui.color_rect4.y;
    printText(global->app.font, global->app.renderer,  global->consts.black_color, "Rouge", &global->consts.rectt,  global->consts.white_color);
    printText(global->app.font, global->app.renderer,  global->consts.black_color, "Vert", &rectt2,  global->consts.white_color);
    printText(global->app.font, global->app.renderer,  global->consts.black_color, "Bleu", &rectt3,  global->consts.white_color);
    printText(global->app.font, global->app.renderer,  global->consts.black_color, "Alpha", &rectt4,  global->consts.white_color);
    SDL_SetRenderDrawColor(global->app.renderer, 0, 0, 255, 255);
    SDL_RenderFillCircle(global, global->ui.color_knob1.x, global->ui.color_knob1.y + 10, 25);
    SDL_RenderFillCircle(global, global->ui.color_knob2.x, global->ui.color_knob2.y + 10, 25);
    SDL_RenderFillCircle(global, global->ui.color_knob3.x, global->ui.color_knob3.y + 10, 25);
    SDL_RenderFillCircle(global, global->ui.color_knob4.x, global->ui.color_knob4.y + 10, 25);
    SDL_RenderPresent(global->app.renderer);
    global->consts.colorR = convertValue((int) SDL_round(global->ui.color_slider_value * 100.0f));
    global->consts.colorG = convertValue((int) SDL_round(global->ui.color_slider_value2 * 100.0f));
    global->consts.colorB = convertValue((int) SDL_round(global->ui.color_slider_value3 * 100.0f));
    global->consts.colorA = convertValue((int) SDL_round(global->ui.color_slider_value4 * 100.0f));
}

void createConfFile() {
    FILE *fptr;
    printf("Writing file\n");
    fptr = fopen("config.txt", "w");
    fprintf(fptr, "\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    fclose(fptr);
}

long int findSize(const char *filename) {
    // opening the file in read mode
    FILE *fp = fopen(filename, "r");

    // checking if the file exist or not
    if (fp == NULL) {
        printf("File Not Found!\n");
        return -1;
    }

    fseek(fp, 0L, SEEK_END);

    // calculating the size of the file
    long int res = ftell(fp);
    // closing the file
    fclose(fp);

    return res;
}

// Envoyer un mouvement
void sendSize(Global *global) {
    int size = (int) strlen(global->net.player1ps);
    int32_t player2size = SDLNet_Read32(&size);
    SDLNet_TCP_Send(global->net.tcpSocket, &player2size, sizeof(player2size));
}

// Recevoir un mouvement
int receiveSize(Global *global) {
    int32_t player2size;
    SDLNet_TCP_Recv(global->net.tcpSocket, &player2size, sizeof(player2size));
    return SDLNet_Read32(&player2size);
}

void sendPseudo(Global *global, int len) {
    SDLNet_TCP_Send(global->net.tcpSocket, global->net.player1ps, len);
}

void receivePseudo(Global *global, int len) {
    SDLNet_TCP_Recv(global->net.tcpSocket, global->net.player2ps, len);
}

void createReplay(Global *global) {
    printf("Writing file\n");
    if (!global->net.isLocal) {
        printf("so : %s\n", global->net.player1ps);
        if (global->net.isServer) {
            sendSize(global);
            sendPseudo(global, strlen(global->net.player1ps) + 1);
            printf("im sending : %s\n", global->net.player1ps);
            int size = receiveSize(global) + 1;
            global->net.player2ps = malloc(size * sizeof(char *));
            receivePseudo(global, size + 1);
        } else {
            int size = receiveSize(global) + 1;
            global->net.player2ps = malloc(size * sizeof(char *));
            receivePseudo(global, size + 1);
            sendSize(global);
            sendPseudo(global, strlen(global->net.player1ps) + 1);
        }
        printf("i got : %s\n", global->net.player2ps);
    }

    int i = 1;
    bool createit = false;
    strcpy(global->ui.filename, "replays/replay1.txt");
    do {
        if (!file_exists(global->ui.filename)) {
            global->game.replayFile = fopen(global->ui.filename, "w");
            if (global->game.replayFile == NULL) {
                printf("Error opening file!\n");
                exit(1);
            }
            printf("File %s created.\n", global->ui.filename);
        } else {
            printf("File %s already exists.\n", global->ui.filename);
            createit = true;
        }
        i++;

        sprintf(global->ui.filename, "replays/replayText%d.txt", i);

    } while (file_exists(global->ui.filename));
    if (createit) {
        global->game.replayFile = fopen(global->ui.filename, "w");
        if (global->game.replayFile == NULL) {
            printf("Error opening file!\n");
            exit(1);
        }
        printf("File %s created.\n", global->ui.filename);
    }
    if (!global->net.isLocal) {
        fprintf(global->game.replayFile, "%s -%s\n", global->net.player1ps, global->net.player2ps);
    } else {
        fprintf(global->game.replayFile, "Joueur 1 -Joueur 2\n");
    }
}

void closereplay(Global *global) {
    fclose(global->game.replayFile);
}

Mix_Chunk *chooseRandSound(Global *global) {
    printf("chooseRandSound\n");
    int randnum = rand() % 4;
    printf("randnum = %d\n", randnum);
    switch (randnum) {
        case 0:
            return global->audio.sound1;
        case 1:
            return global->audio.sound2;
        case 2:
            return global->audio.sound3;
        case 3:
            return global->audio.sound4;
        default:
            return global->audio.sound1;
    }
}

void reprint(Global *global) {
    if (global->net.isLocal || global->net.isServer || global->net.isClient || global->app.inPlayScreen) {
        loadTableau(global);
        print_turn(global);
    } else if (global->app.inPlayMenuScreen) {
        print_play_opts(global);
    } else if (global->app.inChoosingReplayScreen) {
        print_replay_title(global);
        printreplayfiles(global);
    } else if (global->app.inChoosingColorScreen) {
        print_color(global);
    } else if (global->app.inSettingsScreen) {
        print_settings_opts(global);
    } else if (global->app.inBaseMenuScreen) {
        print_menu_opts(global);
    } else if (global->app.inConfigurationScreen) {
        if (strlen(global->ui.inputText) > 0) {
            print_pseudo_maker(global, global->ui.inputText);
        } else {
            print_pseudo_maker(global, " ");
        }
    } else if (global->app.inReplayingScreen) {
    } else if (global->app.inChoosingMusicScreen) {
        print_music_title(global);
        printmusicfiles(global, global->audio.currentMusic);
    } else if (global->game.ended) {
        printText(global->app.font, global->app.renderer,  global->consts.white_color, "Appuyez sur entrée pour revenir au menu.",
                  &global->consts.authors,  global->consts.black_color);
    }
    SDL_RenderPresent(global->app.renderer);
}

TCPsocket createServer(Global * global) {
    IPaddress ip;
    TCPsocket server;

    if (SDLNet_ResolveHost(&ip, NULL, global->consts.PORT) < 0) {
        fprintf(stderr, "SDLNet_ResolveHost: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    server = SDLNet_TCP_Open(&ip);
    if (!server) {
        fprintf(stderr, "SDLNet_TCP_Open: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    printf("En attente d'une connexion...\n");
    TCPsocket client = NULL;
    while (1) {
        client = SDLNet_TCP_Accept(server);
        if (client) {
            printf("Connexion établie.\n");
            break;
        }
        SDL_Delay(100); // Attente de 100 ms
    }

    SDLNet_TCP_Close(server); // Fermer le serveur après la connexion du clientText
    return client;
}

// Connexion à un serveur TCP
TCPsocket createClient(const char *ip, Global * global) {
    IPaddress ipAddr;
    TCPsocket client;

    if (SDLNet_ResolveHost(&ipAddr, ip, global->consts.PORT) < 0) {
        fprintf(stderr, "SDLNet_ResolveHost: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    client = SDLNet_TCP_Open(&ipAddr);
    if (!client) {
        fprintf(stderr, "SDLNet_TCP_Open: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    return client;
}

// Envoyer un mouvement
void sendMove(Global *global, int col) {
    int32_t netCol = SDLNet_Read32(&col);
    SDLNet_TCP_Send(global->net.tcpSocket, &netCol, sizeof(netCol));
}

// Recevoir un mouvement
int receiveMove(Global *global) {
    int32_t netCol;
    SDLNet_TCP_Recv(global->net.tcpSocket, &netCol, sizeof(netCol));
    return SDLNet_Read32(&netCol);
}

void listenForBroadcasts(Global *global) {
    UDPsocket udpSocket;
    UDPpacket *packet;

    udpSocket = SDLNet_UDP_Open(5000);
    if (!udpSocket) {
        fprintf(stderr, "Erreur lors de l'ouverture du socket UDP: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    packet = SDLNet_AllocPacket(512);
    if (!packet) {
        fprintf(stderr, "Erreur lors de l'allocation du paquet UDP: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    global->net.clientCount = 0;
    for (int i = 0; i < 150; i++) {
        printf("En attente d'un message de broadcast...\n");
        printf("i = %d\n", i);
        if (SDLNet_UDP_Recv(udpSocket, packet)) {
            printf("Reçu un message de broadcast: %s\n", (char *) packet->data);
            global->net.clientList[global->net.clientCount] = (char *) packet->data;
            global->net.clientCount++;
        }
        SDL_Delay(100); // Attente de 10s
    }

    SDLNet_FreePacket(packet);
    SDLNet_UDP_Close(udpSocket);
}

void broadcastPlayerInfo(const char *playerName, const char *broadcastIP) {
    UDPsocket udpSocket;
    UDPpacket *packet;

    udpSocket = SDLNet_UDP_Open(0); // 0 pour choisir automatiquement un port
    if (!udpSocket) {
        fprintf(stderr, "Erreur lors de l'ouverture du socket UDP: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    packet = SDLNet_AllocPacket(512);
    if (!packet) {
        fprintf(stderr, "Erreur lors de l'allocation du paquet UDP: %s\n", SDLNet_GetError());
        exit(EXIT_FAILURE);
    }

    IPaddress broadcastAddr;
    SDLNet_ResolveHost(&broadcastAddr, broadcastIP, 5000); // PORT pour l'envoie du message doit être idem que l'autre

    snprintf((char *) packet->data, packet->maxlen, "Player: %s", playerName);
    packet->address = broadcastAddr;
    packet->len = strlen((char *) packet->data) + 1;

    SDLNet_UDP_Send(udpSocket, -1, packet); // -1 signifie que le canal n'est pas lié

    SDLNet_FreePacket(packet);
    SDLNet_UDP_Close(udpSocket);
}

void printClientMenu(Global *global) {
    if (global->net.clientCount == 0) {
        printf("Aucun serveur trouvé.\n");
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Aucun serveur trouvé", "Aucun serveur trouvé.", NULL);
        global->app.inBaseMenuScreen = 1;
        global->app.inChoosingServerScreen = 0;
        reprint(global);
    } else {
        SDL_RenderClear(global->app.renderer);
        SDL_Surface *image = IMG_Load("images/p.jpg");
        SDL_Texture *img_texture = NULL;
        if (!image) {
            printf("Erreur de chargement de l'image : %s", SDL_GetError());
        }
        img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
        SDL_RenderCopy(global->app.renderer, img_texture, NULL, NULL);
        SDL_Rect rects[global->net.clientCount];
        for (int j = 0; j < global->net.clientCount; j++) {
            rects[j].x = global->app.width / 2;
            rects[j].y = global->app.height / global->net.clientCount * (j + 1);
            rects[j].h = 100;
            rects[j].w = 100;
        }
        for (int i = 0; i < global->net.clientCount; i++) {
            printText(global->app.font, global->app.renderer,  global->consts.white_color, global->net.clientList[i], &rects[i],
                       global->consts.black_color);
        }
        SDL_RenderPresent(global->app.renderer);
        printf("Serveurs trouvés :\n");
        for (int i = 0; i < global->net.clientCount; i++) {
            printf("%d. %s\n", i, global->net.clientList[i]);
        }
    }
}

void chooseClientMenu(Global *global) {
    SDL_RenderClear(global->app.renderer);
    SDL_Surface *image = IMG_Load("images/p.jpg");
    SDL_Texture *img_texture = NULL;
    if (!image) {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
    }
    img_texture = SDL_CreateTextureFromSurface(global->app.renderer, image);
    SDL_RenderCopy(global->app.renderer, img_texture, NULL, NULL);
    SDL_Rect rects[global->net.clientCount];
    for (int j = 0; j < global->net.clientCount; j++) {
        rects[j].x = global->app.width / 2;
        rects[j].y = global->app.height / global->net.clientCount * (j + 1);
        rects[j].h = 100;
        rects[j].w = 100;
    }
    for (int i = 0; i < global->net.clientCount; i++) {
        if (i == global->app.indexSelectedForChooseClient) {
            printText(global->app.font, global->app.renderer,  global->consts.yellow_color, global->net.clientList[i], &rects[i],
                       global->consts.black_color);
        } else {
            printText(global->app.font, global->app.renderer,  global->consts.white_color, global->net.clientList[i], &rects[i],
                       global->consts.black_color);
        }
    }
}

SDL_GameController *findController() {
    for (int i = 0; i < SDL_NumJoysticks(); i++) {
        if (SDL_IsGameController(i)) {
            return SDL_GameControllerOpen(i);
        }
    }

    return NULL;
}

SDL_JoystickID getControllerInstanceID(SDL_GameController *controller) {
    return SDL_JoystickInstanceID(
            SDL_GameControllerGetJoystick(controller));
}

Global *init_global_state() {

    Global *global = malloc(sizeof(Global));
    if (!global) {
        fprintf(stderr, "Failed to allocate memory for Global\n");
        return NULL;
    }

    // Consts Initialization
    global->consts.DT_REG = 8;
    global->consts.colorR = 20;
    global->consts.colorG = 25;
    global->consts.colorB = 25;
    global->consts.colorA = 145;
    global->consts.PORT = 42069;

    global->consts.playText = "Play";
    global->consts.replayText = "Regarder une rediffusion";
    global->consts.settingsText = "Paramètres";
    global->consts.quitText = "Quitter";
    global->consts.hostText = "Héberger la connexion";
    global->consts.clientText = "Se connecter à un serveur";
    global->consts.lookupText = "Chercher un serveur";
    global->consts.localText = "Jouer à deux en local";
    global->consts.musicText = "Changer de musique";
    global->consts.retourText = "Retour";
    global->consts.rtmText = "Retour au Menu";
    global->consts.mscolorText = "Modifier la couleur de l'écran";
    global->consts.mpseudoText = "Modifier le pseudo";
    global->consts.loopText = "(L)oop la musique";
    global->consts.autooText = "Lecture (A)utomatique";

    global->consts.echtoexText = "Appuyez sur Echap pour quitter";

    global->consts.authors = (SDL_Rect){0, 400, 100, 100};
    global->consts.rect = (SDL_Rect){100, 100, 100, 100},
    global->consts.dst = (SDL_Rect){0, 0, 0, 0},
    global->consts.recte = (SDL_Rect){100, 140, 100, 100},
    global->consts.rectt = (SDL_Rect){100, 200, 100, 100};
    global->consts.title = (SDL_Rect){350, 15, 100, 100};
    global->consts.fin = (SDL_Rect){0, 450, 100, 100};
    global->consts.black_color = (SDL_Color){0, 0, 0, 255};
    global->consts.red_color = (SDL_Color){255, 0, 0, 255};
    global->consts.yellow_color = (SDL_Color){255, 255, 0, 255};
    global->consts.white_color = (SDL_Color){255, 255, 255, 255};

    global->consts.color_rect = (SDL_Rect){(640 - 500) / 2, 200, 500, 20};
    global->consts.color_rect2 = (SDL_Rect){(640 - 500) / 2, 350, 500, 20};
    global->consts.color_rect3 = (SDL_Rect){(640 - 500) / 2, 500, 500, 20};
    global->consts.color_rect4 = (SDL_Rect){(640 - 500) / 2, 650, 500, 20};
    global->consts.hcolor_rect = (SDL_Rect){(640 - 500) / 2, 180, 500, 60};
    global->consts.hcolor_rect2 = (SDL_Rect){(640 - 500) / 2, 330, 500, 60};
    global->consts.hcolor_rect3 = (SDL_Rect){(640 - 500) / 2, 480, 500, 60};
    global->consts.hcolor_rect4 = (SDL_Rect){(640 - 500) / 2, 630, 500, 60};

    // ----App Context Initialization---- //
    global->app.window = NULL;
    global->app.renderer = NULL;
    global->app.texture = NULL;
    global->app.text = NULL;
    global->app.font = NULL;
    global->app.titleFont = NULL;
    global->app.littleFont = NULL;
    global->app.backgroundFont = NULL;
    global->app.width = 1060;
    global->app.height = 880;

    // ----Game State Initialization---- //

    global->game.menuOpts[0] = global->consts.playText;
    global->game.menuOpts[1] = global->consts.replayText;
    global->game.menuOpts[2] = global->consts.settingsText;
    global->game.menuOpts[3] = global->consts.quitText;

    global->game.settingsOpts[0] = global->consts.mscolorText;
    global->game.settingsOpts[1] = global->consts.mpseudoText;
    global->game.settingsOpts[2] = global->consts.musicText;
    global->game.settingsOpts[3] = global->consts.rtmText;

    global->game.playOpts[0] = global->consts.hostText;
    global->game.playOpts[1] = global->consts.clientText;
    global->game.playOpts[2] = global->consts.localText;
    global->game.playOpts[3] = global->consts.lookupText;
    global->game.playOpts[4] = global->consts.retourText;
    global->game.clientTabList = malloc(10 * sizeof(char *));


    // ----UI State Initialization---- //
    global->ui.color_knob1.y = global->consts.color_rect.y;
    global->ui.color_knob1.h = global->consts.color_rect.h;
    global->ui.color_knob1.w = 20;
    global->ui.color_knob1.x = (global->consts.color_rect.x + global->consts.color_rect.w) - global->ui.color_knob1.w;
    global->ui.color_knob2.y = global->consts.color_rect2.y;
    global->ui.color_knob2.h = global->consts.color_rect2.h;
    global->ui.color_knob2.w = 20;
    global->ui.color_knob2.x = (global->consts.color_rect2.x + global->consts.color_rect2.w) - global->ui.color_knob2.w;
    global->ui.color_knob3.y = global->consts.color_rect3.y;
    global->ui.color_knob3.h = global->consts.color_rect3.h;
    global->ui.color_knob3.w = 20;
    global->ui.color_knob3.x = (global->consts.color_rect3.x + global->consts.color_rect3.w) - global->ui.color_knob3.w;
    global->ui.color_knob4.y = global->consts.color_rect4.y;
    global->ui.color_knob4.h = global->consts.color_rect4.h;
    global->ui.color_knob4.w = 20;
    global->ui.color_knob4.x = (global->consts.color_rect4.x + global->consts.color_rect4.w) - global->ui.color_knob4.w;

    global->ui.color_slider_value = 1.0f;
    global->ui.color_slider_value2 = 1.0f;
    global->ui.color_slider_value3 = 1.0f;
    global->ui.color_slider_value4 = 1.0f;

    global->ui.needEnter = false;
    global->ui.adv = false;

    strcpy(global->ui.inputText, "");
    strcpy(global->ui.path, "");
    strcpy(global->ui.filename, "");
    global->ui.buffer = '\0';

    // ----Audio State Initialization---- //
    global->audio.currentMusicMixMusic = NULL;
    global->audio.sound1 = NULL;
    global->audio.sound2 = NULL;
    global->audio.sound3 = NULL;
    global->audio.sound4 = NULL;
    global->audio.error = NULL;
    global->audio.win = NULL;
    global->audio.lose = NULL;
    global->audio.actsound = NULL;
    global->audio.currentMusic = 0;
    global->audio.loop = 1;
    global->audio.autoMode = 0;
    global->audio.mute = 0;

    // ----Network State Initialization---- //
    global->net.tcpSocket = NULL;
    strcpy(global->net.ip, "");
    global->net.player1ps = NULL;
    global->net.player2ps = NULL;
    global->net.isLocal = 0;
    global->net.isServer = 0;
    global->net.isClient = 0;
    global->net.chooseServerMenu = 0;

    return global;
}

void free_global_state(Global *global) {
    if (!global) return;
    free(global);
}