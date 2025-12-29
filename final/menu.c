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
#include "utils.h"
//  ------------------- VARIABLES GLOBALES ------------------- //


// TODO : Implémenter le multijoueur
// TODO Voir l'envoi du pseudo avec EEEE
// TODO : Faire les vérifs du fichier de config;
// TODO : Handle les errors connes style (config mais pas de config dedans)
// TODO : ranger les fichiers dans des dossiers et cleaner tout

// ------------------- FONCTION PRINCIPALE ------------------- //


int checkForSecret(int argc, char **argv);

void free_everything(Global *global);

int check_for_config(Global *global);

int main(int argc, char *argv[]) {
    int secret = checkForSecret(argc, argv);
    Global *global = init_global_state();
    if (!global) {
        free_everything(global);
        free_global_state(global);
        return EXIT_FAILURE;
    }
    /* On fait toutes nos initialisations ici */
    global->game.secret = secret;

    int statut = EXIT_FAILURE;
    if (init(global) < 0) {
        printf("Failed to init !!");
        free_everything(global);
        free_global_state(global);
        return EXIT_FAILURE;
    }
    SDL_Delay(1000);
    SDL_SetWindowMaximumSize(global->app.window, 1920, 1080);
    SDL_SetWindowMinimumSize(global->app.window, 800, 600);
    check_for_config(global);

    SDL_GameController *controller = findController();
    SDL_Event event;
    SDL_bool quit = SDL_FALSE;
    SDL_bool resized = SDL_FALSE;
    SDL_bool listen = SDL_FALSE;
    int wait = 0;
    while (!quit) {
        SDL_bool renderText = SDL_FALSE;
        SDL_PollEvent(&event);
        if (event.type == SDL_QUIT) quit = SDL_TRUE;
        else if (event.type == SDL_TEXTINPUT) {
            if (global->app.inConfigurationScreen) {
                append(global->ui.inputText, *event.text.text);
                renderText = SDL_TRUE;
            }
            if (global->net.isClient && strlen(global->ui.inputText) < 15 &&
                (*event.text.text == '.' || *event.text.text == '0' || *event.text.text == '1' ||
                 *event.text.text == '2' || *event.text.text == '3' || *event.text.text == '4' ||
                 *event.text.text == '5' || *event.text.text == '6' || *event.text.text == '7' ||
                 *event.text.text == '8' || *event.text.text == '9')) {
                append(global->ui.inputText, *event.text.text);
                renderText = SDL_TRUE;
            }
        } else if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_BACKSPACE ||
                event.key.keysym.sym == SDLK_DELETE && (global->app.inConfigurationScreen || global->net.isClient)) {
                printf("pop !");
                pop(global->ui.inputText);
                renderText = SDL_TRUE;
            } else if (event.key.keysym.sym == SDLK_h && (!global->net.isClient && !global->app.inConfigurationScreen)) {
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Help",
                                         "Appuyez sur Echap pour quitter.\nAppuyez sur Entrée pour valider.\nUtilisez les flèches directionnelles pour vous déplacer dans les menus.",
                                         NULL);
            } else {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                    up:
                        printf("sym up\n");
                        if (global->app.inBaseMenuScreen) {
                            (global->app.indexSelectedForMenu == 0) ? global->app.indexSelectedForMenu = 3
                                                                    : global->app.indexSelectedForMenu--;
                            print_menu_opts(global);
                        }
                        if (global->app.inPlayMenuScreen) {
                            (global->app.indexSelectedForPlayMenu == 0) ? global->app.indexSelectedForPlayMenu = 4
                                                                        : global->app.indexSelectedForPlayMenu--;
                            print_play_opts(global);
                        }
                        if (global->app.inSettingsScreen) {
                            (global->app.indexSelectedForSettings == 0) ? global->app.indexSelectedForSettings = 3
                                                                        : global->app.indexSelectedForSettings--;
                            print_settings_opts(global);
                        }
                        if (global->app.inChoosingReplayScreen) {
                            (global->app.indexSelectedForReplayFile == 0) ? global->app.indexSelectedForReplayFile =
                                                                                    global->game.maxFiles - 2
                                                                          : global->app.indexSelectedForReplayFile--;
                            print_files(global, global->app.indexSelectedForReplayFile, global->game.maxFiles);
                        }
                        if (global->app.inChoosingMusicScreen) {
                            (global->audio.currentMusic == 0) ? global->audio.currentMusic = 5
                                                              : global->audio.currentMusic--;
                            printmusicfiles(global, global->audio.currentMusic);
                        }
                        if (global->app.inChoosingServerScreen) {
                            (global->app.indexSelectedForChooseClient == 0) ? global->app.indexSelectedForChooseClient =
                                                                                      global->net.clientCount - 1
                                                                            : global->app.indexSelectedForChooseClient--;
                            chooseClientMenu(global);
                        }
                        break;
                    case SDLK_DOWN:
                    down:
                        printf("sym down\n");
                        if (global->app.inBaseMenuScreen) {
                            (global->app.indexSelectedForMenu == 3) ? global->app.indexSelectedForMenu = 0
                                                                    : global->app.indexSelectedForMenu++;
                            print_menu_opts(global);
                        }
                        if (global->app.inPlayMenuScreen) {
                            (global->app.indexSelectedForPlayMenu == 4) ? global->app.indexSelectedForPlayMenu = 0
                                                                        : global->app.indexSelectedForPlayMenu++;
                            print_play_opts(global);
                        }
                        if (global->app.inSettingsScreen) {
                            (global->app.indexSelectedForSettings == 3) ? global->app.indexSelectedForSettings = 0
                                                                        : global->app.indexSelectedForSettings++;
                            print_settings_opts(global);
                        }
                        if (global->app.inChoosingReplayScreen) {
                            (global->app.indexSelectedForReplayFile == global->game.maxFiles - 2)
                            ? global->app.indexSelectedForReplayFile = 0 : global->app.indexSelectedForReplayFile++;
                            print_files(global, global->app.indexSelectedForReplayFile, global->game.maxFiles);
                        }
                        if (global->app.inChoosingMusicScreen) {
                            (global->audio.currentMusic == 5) ? global->audio.currentMusic = 0
                                                              : global->audio.currentMusic++;
                            printmusicfiles(global, global->audio.currentMusic);
                        }
                        if (global->app.inChoosingServerScreen) {
                            (global->app.indexSelectedForChooseClient == 5)
                            ? global->app.indexSelectedForChooseClient = 0 : global->app.indexSelectedForChooseClient++;
                            chooseClientMenu(global);
                        }
                        break;
                    case SDLK_LEFT:
                    left:
                        printf("sym left\n '%s'\n", global->net.player1ps);
                        if ((global->app.inPlayScreen && global->net.isLocal && !global->game.ended) ||
                            (global->app.inPlayScreen && global->net.isServer && global->game.joueur == 1) ||
                            (global->app.inPlayScreen && global->net.isClient && global->game.joueur == 2)) {
                            (global->app.indexSelectedForSelectColumn == 0)
                            ? global->app.indexSelectedForSelectColumn = 6 : global->app.indexSelectedForSelectColumn--;
                            printf("sym left : global->app.indexSelectedForSelectColumn = %d\n",
                                   global->app.indexSelectedForSelectColumn);
                            loadTableau(global);
                            SDL_Delay(10);
                            printChooseArrow(global, global->app.indexSelectedForSelectColumn);
                        }
                        break;
                    case SDLK_RIGHT:
                    right:
                        printf("sym right\n");
                        if ((global->app.inPlayScreen && global->net.isLocal && !global->game.ended) ||
                            (global->app.inPlayScreen && global->net.isServer && global->game.joueur == 1) ||
                            (global->app.inPlayScreen && global->net.isClient && global->game.joueur == 2)) {
                            (global->app.indexSelectedForSelectColumn == 6)
                            ? global->app.indexSelectedForSelectColumn = 0 : global->app.indexSelectedForSelectColumn++;
                            printf("sym right : global->app.indexSelectedForSelectColumn = %d\n",
                                   global->app.indexSelectedForSelectColumn);
                            loadTableau(global);
                            SDL_Delay(10);
                            printChooseArrow(global, global->app.indexSelectedForSelectColumn);
                        }
                        break;
                    case SDLK_ESCAPE:
                    escape:
                        if (global->app.inBaseMenuScreen) {
                            quit = SDL_TRUE;
                        } else if (global->app.inSettingsScreen) {
                            global->app.inBaseMenuScreen = 1;
                            global->app.inSettingsScreen = 0;
                            print_menu_opts(global);
                        } else if (global->app.inChoosingReplayScreen) {
                            global->app.inBaseMenuScreen = 1;
                            global->app.inChoosingReplayScreen = 0;
                            print_menu_opts(global);
                        } else if (global->app.inPlayMenuScreen) {
                            global->app.inBaseMenuScreen = 1;
                            global->app.inPlayMenuScreen = 0;
                            print_menu_opts(global);
                        } else if (global->app.inPlayScreen && global->net.isLocal) {
                            global->app.inBaseMenuScreen = 1;
                            global->app.inPlayScreen = 0;
                            global->net.isLocal = 0;
                            if (!global->game.ended) {
                                fclose(global->game.replayFile);
                                remove(global->ui.filename);
                                printf("File deleted.\n");
                            }
                            print_menu_opts(global);
                        } else if (global->app.inConfigurationScreen) {
                            quit = SDL_TRUE;
                        } else if (global->app.inChoosingMusicScreen) {
                            global->app.inSettingsScreen = 1;
                            global->app.inChoosingMusicScreen = 0;
                            print_settings_opts(global);
                        } else if (global->net.isServer) {
                            global->app.inBaseMenuScreen = 1;
                            global->net.isServer = 0;
                            SDLNet_TCP_Close(global->net.tcpSocket);
                            print_menu_opts(global);
                        } else if (global->net.isClient) {
                            global->app.inBaseMenuScreen = 1;
                            global->net.isClient = 0;
                            SDLNet_TCP_Close(global->net.tcpSocket);
                            print_menu_opts(global);
                        } else if (global->app.inReplayingScreen) {
                            global->app.inChoosingReplayScreen = 1;
                            global->app.inReplayingScreen = 0;
                            SDL_RenderClear(global->app.renderer);
                            print_replay_title(global);
                            global->game.maxFiles = printreplayfiles(global);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (global->app.inChoosingColorScreen) {
                            global->app.inChoosingColorScreen = 0;
                            global->app.inSettingsScreen = 1;
                            char text[20];
                            char text2[20];
                            char text3[20];
                            char text4[20];
                            strcpy(text, "Red:");
                            strcpy(text2, "Green:");
                            strcpy(text3, "Blue:");
                            strcpy(text4, "Alpha:");
                            char num[4];
                            sprintf(num, "%d", global->consts.colorR);
                            strcat(text, num);
                            sprintf(num, "%d", global->consts.colorG);
                            strcat(text2, num);
                            sprintf(num, "%d", global->consts.colorB);
                            strcat(text3, num);
                            sprintf(num, "%d", global->consts.colorA);
                            strcat(text4, num);
                            replacer(RED, text);
                            replacer(GREEN, text2);
                            replacer(BLUE, text3);
                            replacer(ALPHA, text4);
                            print_settings_opts(global);
                        } else if (global->game.ended) {
                            global->game.ended = 0;
                            global->app.inPlayScreen = 0;
                            global->app.inBaseMenuScreen = 1;
                            global->net.isLocal = 0;
                            global->net.isServer = 0;
                            global->net.isClient = 0;
                            global->app.indexSelectedForSelectColumn = 0;
                            print_menu_opts(global);
                        }
                        break;
                    case SDLK_RETURN:
                    enter:
                        if (global->app.inConfigurationScreen) {
                            char etet[70];
                            strcpy(etet, "Pseudo:");
                            strcat(etet, global->ui.inputText);
                            replacer(PSEUDO, etet);
                            global->app.inBaseMenuScreen = 1;
                            global->app.inConfigurationScreen = 0;
                            print_menu_opts(global);

                            SDL_StopTextInput();

                        } else if (global->app.inBaseMenuScreen) {
                            printf("You selected : %s\n",
                                   global->game.menuOpts[global->app.indexSelectedForMenu]); // A enlever
                            switch (global->app.indexSelectedForMenu) {
                                case 0:
                                    global->app.inBaseMenuScreen = 0;
                                    global->app.inPlayMenuScreen = 1;
                                    print_play_opts(global);
                                    broadcastPlayerInfo(global->net.player1ps, "255.255.255.255");
                                    break;
                                case 1:
                                    global->app.inChoosingReplayScreen = 1;
                                    global->app.inBaseMenuScreen = 0;
                                    SDL_RenderClear(global->app.renderer);
                                    print_replay_title(global);
                                    global->game.maxFiles = printreplayfiles(global);
                                    SDL_RenderPresent(global->app.renderer);
                                    break;
                                case 2:
                                    global->app.inBaseMenuScreen = 0;
                                    global->app.inSettingsScreen = 1;
                                    global->app.indexSelectedForMenu = 0;
                                    print_settings_opts(global);
                                    break;
                                case 3:
                                    quit = SDL_TRUE;
                                    break;
                                default:
                                    break;
                            }
                        } else if (global->app.inSettingsScreen) {
                            printf("You selected : %s\n",
                                   global->game.settingsOpts[global->app.indexSelectedForSettings]); // A enlever
                            switch (global->app.indexSelectedForSettings) {
                                case 0:
                                    global->app.inSettingsScreen = 0;
                                    global->app.inChoosingColorScreen = 1;
                                    print_bg(global);
                                    print_color(global);
                                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Changement de Couleur",
                                                             "Appuyez sur Echap pour quitter.", NULL);
                                    break;
                                case 1:
                                    global->app.inSettingsScreen = 0;
                                    global->app.inConfigurationScreen = 1;

                                    SDL_StartTextInput();

                                    print_pseudo_maker(global, " ");
                                    break;
                                case 2:
                                    global->app.inSettingsScreen = 0;
                                    global->app.inChoosingMusicScreen = 1;
                                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Changement de Musique",
                                                             "Appuyez sur Echap pour quitter.\nAppuyez sur A pour jouer la musique actuelle.\nAppuyez sur L pour jouer la musique en boucle.\nAppuyez sur + pour augmenter le volume.\nAppuyez sur - pour diminuer le volume.\nAppuyez sur M pour couper la musique.\nAppuyez sur P pour mettre en pause la musique.",
                                                             NULL);
                                    if (global->audio.mute) {
                                        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Mute",
                                                                 "La musique est actuellement en mute.\nAppuyez sur M pour la remettre.",
                                                                 NULL);
                                    }
                                    printmusicfiles(global, global->audio.currentMusic);
                                    break;
                                case 3:
                                    global->app.inBaseMenuScreen = 1;
                                    global->app.inSettingsScreen = 0;
                                    global->app.indexSelectedForSettings = 0;
                                    print_menu_opts(global);
                                    break;
                                default:
                                    break;
                            }
                        } else if (global->app.inPlayMenuScreen) {
                            printf("You selected : %s\n",
                                   global->game.playOpts[global->app.indexSelectedForPlayMenu]); // A enlever
                            switch (global->app.indexSelectedForPlayMenu) {
                                case 0:
                                    global->app.inPlayMenuScreen = 0;
                                    global->net.isServer = 1;
                                    print_bg(global);
                                    printText(global->app.font, global->app.renderer, global->consts.white_color, "Votre IP est :",
                                              &global->consts.rect, global->consts.black_color);
                                    printText(global->app.font, global->app.renderer, global->consts.white_color,

                                              get_ip(),

                                              &global->consts.recte, global->consts.black_color);
                                    printText(global->app.font, global->app.renderer, global->consts.white_color,
                                              "Donnez cette adresse IP à votre adversaire !", &global->consts.rectt, global->consts.black_color);
                                    SDL_RenderPresent(global->app.renderer);
                                    global->net.tcpSocket = createServer(global);
                                    global->app.inPlayScreen = 1;
                                    SDL_RenderClear(global->app.renderer);
                                    createTab(global);
                                    createReplay(global);
                                    createTableau(global);
                                    loadTableau(global);
                                    break;
                                case 1:

                                    SDL_StartTextInput();

                                    global->app.inPlayMenuScreen = 0;
                                    global->net.isClient = 1;
                                    print_ip_renderer(global, " ");
                                    break;
                                case 2:
                                    createTab(global);
                                    SDL_SetRenderDrawColor(global->app.renderer, 147, 172, 234, 145);
                                    SDL_RenderFillRect(global->app.renderer, NULL);
                                    SDL_RenderPresent(global->app.renderer);
                                    SDL_Delay(500);
                                    loadSounds(global);
                                    global->app.inPlayMenuScreen = 0;
                                    global->app.indexSelectedForPlayMenu = 0;
                                    global->app.inPlayScreen = 1;
                                    global->net.isLocal = 1;
                                    createReplay(global);
                                    createTableau(global);
                                    print_turn(global);
                                    break;
                                case 3:
                                    global->app.inPlayMenuScreen = 0;
                                    global->app.inChoosingServerScreen = 1;
                                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Recherche de serveurs",
                                                             "La fonction avait pour but d'effectuer une recherche asynchrone de joueurs. Une fois les joueurs trouvés, elle affichait une liste de ces mêmes joueurs.\n Il fallait ensuite choisir la personne avec qui l'on voulait jouer, pour que celle-ci ne reçoive une notification de demande de connexion, qu'elle devait accepter, ou non, si elle voulait jouer.\n Cette fonction n'est pas réalisable en C, mais on a commencé à la réaliser.",
                                                             NULL);
                                    listenForBroadcasts(global);
                                    printClientMenu(global);
                                    break;
                                case 4:
                                    global->app.inBaseMenuScreen = 1;
                                    global->app.inPlayMenuScreen = 0;
                                    global->app.indexSelectedForPlayMenu = 0;
                                    print_menu_opts(global);
                                    break;
                                default:
                                    break;
                            }
                        } else if (global->app.inPlayScreen && global->net.isLocal && !global->game.ended) {
                            SDL_RenderClear(global->app.renderer);
                            loadTableau(global);
                            SDL_Delay(50);
                            InsertCoin(global, global->app.indexSelectedForSelectColumn);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (global->game.ended) {
                            global->game.ended = 0;
                            global->app.inPlayScreen = 0;
                            global->app.inBaseMenuScreen = 1;
                            global->net.isLocal = 0;
                            global->app.indexSelectedForSelectColumn = 0;
                            global->game.joueur = 1;
                            closereplay(global);
                            createTab(global);
                            print_menu_opts(global);
                        } else if (global->app.inChoosingReplayScreen) {
                            replayGame(global);
                            createTab(global);
                            global->app.inChoosingReplayScreen = 0;
                            global->app.inBaseMenuScreen = 1;
                        } else if (global->app.inChoosingMusicScreen) {
                            launchMusic(global);
                            if (global->audio.autoMode) {
                                replacer(LOOP, "All:1");
                            } else {
                                replacer(LOOP, "All:0");
                            }
                            global->app.inChoosingMusicScreen = 0;
                            global->app.inSettingsScreen = 1;
                            print_settings_opts(global);
                        } else if (global->net.isClient && !global->app.inPlayScreen) {
                            printf("Trying to connect to server...\n");

                            SDL_StopTextInput();

                            char *ip = global->ui.inputText;
                            printf("IP : %s\n", ip);
                            global->net.tcpSocket = createClient(ip, global);
                            global->app.inPlayScreen = 1;
                            SDL_RenderClear(global->app.renderer);
                            createTab(global);
                            createReplay(global);
                            createTableau(global);
                            loadTableau(global);
                            print_turn(global);
                        } else if (global->net.isClient && global->app.inPlayScreen && !global->game.ended &&
                                   global->game.joueur == 2) // clientText turn -> serveur
                        {
                            SDL_RenderClear(global->app.renderer);
                            loadTableau(global);
                            SDL_Delay(10);
                            sendMove(global, global->app.indexSelectedForSelectColumn);
                            InsertCoin(global, global->app.indexSelectedForSelectColumn);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (global->net.isServer && global->app.inPlayScreen && !global->game.ended &&
                                   global->game.joueur == 1) {
                            SDL_RenderClear(global->app.renderer);
                            loadTableau(global);
                            SDL_Delay(10);
                            sendMove(global, global->app.indexSelectedForSelectColumn);
                            InsertCoin(global, global->app.indexSelectedForSelectColumn);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (global->ui.adv && global->ui.needEnter) {
                            global->ui.needEnter = false;
                        } else if (global->app.inChoosingServerScreen) {
                            printf("You selected : %s\n",
                                   global->net.clientList[global->app.indexSelectedForChooseClient]); // A enlever
                            char *ip = global->net.clientList[global->app.indexSelectedForChooseClient];
                            printf("IP : %s\n", ip);
                            global->net.tcpSocket = createClient(ip, global);
                            global->app.inPlayScreen = 1;
                            global->app.inChoosingServerScreen = 0;
                            SDL_RenderClear(global->app.renderer);
                            createTab(global);
                            createReplay(global);
                            createTableau(global);
                            loadTableau(global);
                            print_turn(global);
                        }
                        break;
                    case SDLK_m:
// mute music and all sounds
                        global->audio.mute = !global->audio.mute;
                        if (global->audio.mute) {
                            Mix_PauseMusic();

                            Mix_Pause(-1);
                            replacer(MUTE, "Mute:1");
                        } else {
                            Mix_ResumeMusic();

                            Mix_Resume(-1);
                            replacer(MUTE, "Mute:0");
                        }
                        break;
                    case SDLK_p: {
// pause music
                        if (

                                Mix_PausedMusic()

                                == 1) {
                            Mix_ResumeMusic();

                        } else {
                            Mix_PauseMusic();

                        }
                        break;
                    }
                    case SDLK_a:
// loopText through music
                        printf("aaaaa\n");
                        if (global->app.inChoosingMusicScreen) {
                            printmusicfiles(global, global->audio.currentMusic);
                            global->audio.loop = 0;
                            global->audio.autoMode = 1;

                            Mix_HookMusicFinished(musicFinishedCallback(global));

                        }
                        break;
                    case SDLK_l:
                        printf("lllll\n");
// auto playText music
                        if (global->app.inChoosingMusicScreen) {
                            printmusicfiles(global, global->audio.currentMusic);
                            Mix_PlayMusic(global->audio.currentMusicMixMusic, -1);
                            global->audio.autoMode = 0;
                            global->audio.loop = 1;
                        }
                        break;
                    case SDLK_PLUS:
                    case SDLK_KP_PLUS:
                        if (Mix_VolumeMusic(-1) < 128) {
                            Mix_VolumeMusic(Mix_VolumeMusic(

                                    -1) + 2);
                        }
                        break;
                    case SDLK_MINUS:
                    case SDLK_KP_MINUS:
                        if (Mix_VolumeMusic(-1) > 0) {
                            Mix_VolumeMusic(Mix_VolumeMusic(

                                    -1) - 2);
                        }
                        break;
                    default:
                        break;
                }
            }
        } else if (event.type == SDL_WINDOWEVENT) {
            switch (event.window.event) {
                case SDL_WINDOWEVENT_RESIZED:
                    SDL_Log("Window %d resized to %dx%d", event.window.windowID, event.window.data1,
                            event.window.data2);
                    resized = SDL_TRUE;
                    break;
                case SDL_WINDOWEVENT_SIZE_CHANGED:
                    SDL_Log("Window %d size changed to %dx%d", event.window.windowID, event.window.data1,
                            event.window.data2);
                    resized = SDL_TRUE;
                    break;
            }
            if (resized) {
                resized = SDL_FALSE;
                reprint(global);
            }
        } else if (event.type == SDL_MOUSEMOTION) {
            const SDL_Point pt = {event.motion.x, event.motion.y};
            if (global->app.inChoosingColorScreen) {
                if (SDL_PointInRect(&pt, &global->consts.hcolor_rect) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - global->consts.color_rect.x);
                    global->ui.color_slider_value = (fx / ((float) global->consts.color_rect.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 1! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value * 100.0f));
                    global->ui.color_knob1.x = pt.x - (global->ui.color_knob1.w / 2);
                    global->ui.color_knob1.x = SDL_max(global->ui.color_knob1.x, global->consts.color_rect.x);
                    global->ui.color_knob1.x = SDL_min(global->ui.color_knob1.x,
                                                       (global->consts.color_rect.x + global->consts.color_rect.w) - global->ui.color_knob1.w);
                } else if (SDL_PointInRect(&pt, &global->consts.hcolor_rect2) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - global->consts.color_rect2.x);
                    global->ui.color_slider_value2 = (fx / ((float) global->consts.color_rect2.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 2 ! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value2 * 100.0f));
                    global->ui.color_knob2.x = pt.x - (global->ui.color_knob2.w / 2);
                    global->ui.color_knob2.x = SDL_max(global->ui.color_knob2.x, global->consts.color_rect2.x);
                    global->ui.color_knob2.x = SDL_min(global->ui.color_knob2.x,
                                                       (global->consts.color_rect2.x + global->consts.color_rect2.w) - global->ui.color_knob2.w);
                } else if (SDL_PointInRect(&pt, &global->consts.hcolor_rect3) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - global->consts.color_rect3.x);
                    global->ui.color_slider_value3 = (fx / ((float) global->consts.color_rect3.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 3! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value3 * 100.0f));
                    global->ui.color_knob3.x = pt.x - (global->ui.color_knob3.w / 2);
                    global->ui.color_knob3.x = SDL_max(global->ui.color_knob3.x, global->consts.color_rect3.x);
                    global->ui.color_knob3.x = SDL_min(global->ui.color_knob3.x,
                                                       (global->consts.color_rect3.x + global->consts.color_rect3.w) - global->ui.color_knob3.w);
                } else if (SDL_PointInRect(&pt, &global->consts.hcolor_rect4) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - global->consts.color_rect4.x);
                    global->ui.color_slider_value4 = (fx / ((float) global->consts.color_rect4.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 4! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value4 * 100.0f));
                    global->ui.color_knob4.x = pt.x - (global->ui.color_knob4.w / 2);
                    global->ui.color_knob4.x = SDL_max(global->ui.color_knob4.x, global->consts.color_rect4.x);
                    global->ui.color_knob4.x = SDL_min(global->ui.color_knob4.x,
                                                       (global->consts.color_rect4.x + global->consts.color_rect4.w) - global->ui.color_knob4.w);
                }
                print_bg(global);
                print_color(global);
            }
        } else if (event.type == SDL_CONTROLLERDEVICEADDED) {
            if (!controller) {
                controller = SDL_GameControllerOpen(event.cdevice.which);
            }
        } else if (event.type == SDL_CONTROLLERDEVICEREMOVED) {
            if (controller && event.cdevice.which == getControllerInstanceID(controller)) {
                SDL_GameControllerClose(controller);
                controller = findController();
            }
        } else if (event.type == SDL_CONTROLLERBUTTONDOWN) {
            if (controller && event.cdevice.which == getControllerInstanceID(controller)) {
                switch (event.cbutton.button) {
                    case SDL_CONTROLLER_BUTTON_A:
                        printf("A pressed!");
                        goto enter;
                        break;
                    case SDL_CONTROLLER_BUTTON_B:
                        printf("B pressed!");
                        goto escape;
                        break;
                }
            }
        }
        if (renderText) {
// Text is not empty
            if (strlen(global->ui.inputText) > 0) {
// Render new text
                if (global->app.inConfigurationScreen) {
                    setWindowColor(global->app.renderer, global->consts.black_color);
                    print_pseudo_maker(global, global->ui.inputText);
                }
                if (global->net.isClient) {
                    print_bg(global);
                    print_ip_renderer(global, global->ui.inputText);
                    printf("gothee\n"); // effacer
                }
            }
// Text is empty
            else {
                printf("Empty text\n");
// Render space texture
                if (global->app.inConfigurationScreen) {
                    setWindowColor(global->app.renderer, global->consts.black_color);
                    print_pseudo_maker(global, " ");
                }
                if (global->net.isClient) {
                    print_bg(global);
                    print_ip_renderer(global, " ");
                }
            }
        }
        if (global->app.inPlayScreen && !global->game.ended && (global->net.isClient || global->net.isServer)) {
            print_turn(global);
            if (global->net.isClient && global->game.joueur == 1) {
                int ec = receiveMove(global);
                SDL_RenderClear(global->app.renderer);
                printTab(global);
                loadTableau(global);
                InsertCoin(global, ec);
                SDL_RenderPresent(global->app.renderer);
            } else if (global->net.isServer && global->game.joueur == 2) {
                int ec = receiveMove(global);
                SDL_RenderClear(global->app.renderer);
                printTab(global);
                loadTableau(global);
                InsertCoin(global, ec);
                SDL_RenderPresent(global->app.renderer);
            }
        }
        if (controller) {
            float x = (float) SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX) / (float) INT16_MAX;
            float y = (float) SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY) / (float) INT16_MAX;
            if (listen) {
                if (x < -0.5f) {
                    printf("left\n");
                    listen = SDL_FALSE;
                    goto left;
                } else if (x > 0.5f) {
                    printf("right\n");
                    listen = SDL_FALSE;
                    goto right;
                } else if (y < -0.5f) {
                    printf("up\n");
                    listen = SDL_FALSE;
                    goto up;
                } else if (y > 0.5f) {
                    printf("down\n");
                    listen = SDL_FALSE;
                    goto down;
                }
            } else {
                wait++;
                printf("wait : %d\n", wait);
            }
            if (wait == 50) {
                listen = SDL_TRUE;
                wait = 0;
            }
        }
        SDL_Delay(5);
    }
    printf("Byeeeee");
    statut = EXIT_SUCCESS;
    SDL_StopTextInput();
    free_everything(global);
    return statut;
}

void free_everything(Global *global) {
    if (NULL != global->app.renderer)
        SDL_DestroyRenderer(global->app.renderer);
    if (NULL != global->app.texture)
        SDL_DestroyTexture(global->app.texture);
    if (NULL != global->app.window)
        SDL_DestroyWindow(global->app.window);
    TTF_CloseFont(global->app.font);
    TTF_CloseFont(global->app.littleFont);
    TTF_CloseFont(global->app.titleFont);
    TTF_Quit();
    SDLNet_Quit();
    Mix_FreeChunk(global->audio.sound1);
    Mix_FreeChunk(global->audio.sound2);
    Mix_FreeChunk(global->audio.sound3);
    Mix_FreeChunk(global->audio.sound4);
    Mix_FreeChunk(global->audio.error);
    Mix_FreeChunk(global->audio.win);
    Mix_FreeChunk(global->audio.actsound);
    Mix_FreeMusic(global->audio.currentMusicMixMusic);
    SDL_Quit();
    global->audio.currentMusicMixMusic = NULL;
    global->audio.actsound = NULL;
    free_global_state(global);
}

int checkForSecret(int argc, char **argv) {
    int secret;
    if (argc == 2 && strcmp(SECRET, argv[1]) == 0) {
        printf("You found the secret !\n");
        printf("You can now playText with the secret music !\n");
        secret = 1;
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Secret",
                                 "You found the secret !\nYou can now playText with the secret music !", NULL);
    } else {
        printf("You didn't find the secret :(\n");
        printf("You can't playText with the secret music :(\n");
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Secret",
                                 "You didn't find the secret :(\nYou can't playText with the secret music :(", NULL);
        secret = 0;
    }
    return secret;
}

int check_for_config(Global *global) {
    DIR *test = opendir("replays");
    DIR *test2 = opendir("music");
    long int res = findSize("config.txt");
    if (file_exists("config.txt") && test && res > 15 && test2) {
        global->app.inConfigurationScreen = 0;
        global->app.inBaseMenuScreen = 1;
        closedir(test);
        print_menu_opts(global);
        get_user_vars(global);
        if (global->ui.path[0] != '\0') {
            char text[50];
            strcpy(text, "music/music");
            char num[2];
            num[0] = global->audio.currentMusic + '0';
            num[1] = '\0';
            strcat(text, num);
            global->audio.currentMusicMixMusic = Mix_LoadMUS(global->ui.path);
            if (!global->audio.currentMusicMixMusic) {
                printf("Error loading music: %s\n", Mix_GetError());
                return -1;
            }
            // Play music forever
            if (!global->audio.mute) {
                if (global->audio.autoMode) {
                    Mix_PlayMusic(global->audio.currentMusicMixMusic, 0);
                    Mix_HookMusicFinished(musicFinishedCallback(global));
                } else {
                    Mix_PlayMusic(global->audio.currentMusicMixMusic, -1);
                }
            }
        }
    } else {
        if (!test2) {
            printf("Music folder not found.\n");
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Music folder not found",
                                     "The music folder was not found.\nPlease create a folder named \"music\" in the same directory as the executable.\nThen, put your music files in it.\nYou can find some music files in the \"music\" folder of the project.",
                                     NULL);
            return -1;
        }
    }
    global->app.inConfigurationScreen = 1;
    global->app.inBaseMenuScreen = 0;
#ifdef __unix__
    int createDirectory = mkdir("replays", 777);
#else
    int createDirectory = mkdir("replays");
#endif
    if (!createDirectory) {
        printf("Directory created.\n");
    } else {
        printf("Unable to create directory. Maybe it is already there ?\n");
        DIR *dir = opendir("replays");
        if (dir) {
            printf("Directory already exists.\n");
            closedir(dir);
        } else if (ENOENT == errno) {
            printf("Directory doesn't exist.\n");
        } else {
            printf("Error while checking if directory exists.\n");
        }
    }
    createConfFile();
    SDL_StartTextInput();
    setWindowColor(global->app.renderer, global->consts.black_color);
    print_pseudo_maker(global, " ");
    chmod("replays", 0777);
    return 0;
}
