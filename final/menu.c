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

int num = 0, nus = 0, nup = 0, nuc = 0, nuch = 0;
int fmplay = 0, fmreplay = 0, fccolor = 0, fsettings = 0, fmenu = 0, fchserv = 0, fplay = 0, fconfig = 1, freplay = 0,
        fchmusic = 0; // Flags pour dire où on est dans l'app !!!
int ccpt = 0;


// TODO : Implémenter le multijoueur
// TODO Voir l'envoi du pseudo avec EEEE
// TODO : Faire les vérifs du fichier de config;
// TODO : Handle les errors connes style (config mais pas de config dedans)
// TODO : ranger les fichiers dans des dossiers et cleaner tout

// ------------------- FONCTION PRINCIPALE ------------------- //


int main(int argc, char *argv[]) {
    int secret;
    if (argc == 2 && strcmp(SECRET, argv[1]) == 0) {
        printf("You found the secret !\n");
        printf("You can now playText with the secret musicText !\n");
        secret = 1;
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Secret",
                                 "You found the secret !\nYou can now playText with the secret musicText !", NULL);
    } else {
        printf("You didn't find the secret :(\n");
        printf("You can't playText with the secret musicText :(\n");
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Secret",
                                 "You didn't find the secret :(\nYou can't playText with the secret musicText :(",
                                 NULL);
        secret = 0;
    }
    Global *global = init_global_state();
    if (!global) {
        free_global_state(global);
        return EXIT_FAILURE;
    }
    /* On fait toutes nos initialisations ici */
    global->game.secret = secret;

    int statut = EXIT_FAILURE;
    if (init(global) < 0) {
        goto Quit;
    }
    SDL_Delay(1000);
    SDL_SetWindowMaximumSize(global->app.window, 1920, 1080);
    SDL_SetWindowMinimumSize(global->app.window, 800, 600);
    DIR *test = opendir("replays");
    DIR *test2 = opendir("musicText");
    long int res = findSize("config.txt");
    if (file_exists("config.txt") && test && res > 15 && test2) {
        fconfig = 0;
        fmenu = 1;
        closedir(test);
        print_menu_opts(global);
        get_user_vars(global);
        if (global->ui.path[0] != '\0') {
            char text[50];
            strcpy(text, "musicText/musicText");
            char num[2];
            num[0] = global->audio.currentMusic + '0';
            num[1] = '\0';
            strcat(text, num);
            global->audio.currentMusicMixMusic = Mix_LoadMUS(global->ui.path);
            if (!global->audio.currentMusicMixMusic) {
                printf("Error loading musicText: %s\n", Mix_GetError());
                return false;
            }
            // Play musicText forever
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
                                     "The musicText folder was not found.\nPlease create a folder named \"musicText\" in the same directory as the executable.\nThen, put your musicText files in it.\nYou can find some musicText files in the \"musicText\" folder of the project.",
                                     NULL);
            goto Quit;
        }
        fconfig = 1;
        fmenu = 0;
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
        setWindowColor(global->app.renderer, black_color);
        print_pseudo_maker(global, " ");
    }
    chmod("replays", 0777);
    SDL_GameController *controller = findController();
    SDL_Event event;
    SDL_bool quit = SDL_FALSE;
    SDL_bool resized = SDL_FALSE;
    SDL_bool listen = SDL_FALSE;
    int wait = 0;
    while (!quit) {
        SDL_bool renderText = SDL_FALSE;
        SDL_PollEvent(&event);
        if (event.type == SDL_QUIT)
            quit = SDL_TRUE;
        else if (event.type == SDL_TEXTINPUT) {
            if (fconfig) {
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
                event.key.keysym.sym == SDLK_DELETE && (fconfig || global->net.isClient)) {
                printf("pop !");
                pop(global->ui.inputText);
                renderText = SDL_TRUE;
            } else if (event.key.keysym.sym == SDLK_h && (!global->net.isClient && !fconfig)) {
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Help",
                                         "Appuyez sur Echap pour quitter.\nAppuyez sur Entrée pour valider.\nUtilisez les flèches directionnelles pour vous déplacer dans les menus.",
                                         NULL);
            } else {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                    up:
                        printf("sym up\n");
                        if (fmenu) {
                            (num == 0) ? num = 3 : num--;
                            print_menu_opts(global, num);
                        }
                        if (fmplay) {
                            (nup == 0) ? nup = 4 : nup--;
                            print_play_opts(global, nup);
                        }
                        if (fsettings) {
                            (nus == 0) ? nus = 3 : nus--;
                            print_settings_opts(global, nus);
                        }
                        if (fmreplay) {
                            (global->game.indexOfReplayFile == 0) ? global->game.indexOfReplayFile = global->game.maxFiles - 2 : global->game.indexOfReplayFile--;
                            print_files(global, global->game.indexOfReplayFile, global->game.maxFiles);
                        }
                        if (fchmusic) {
                            (global->audio.currentMusic == 0) ? global->audio.currentMusic = 5
                                                              : global->audio.currentMusic--;
                            printmusicfiles(global, global->audio.currentMusic);
                        }
                        if (fchserv) {
                            (nuch == 0) ? nuch = global->net.clientCount - 1 : nuch--;
                            chooseClientMenu(global->net.clientList, nuch);
                        }
                        break;
                    case SDLK_DOWN:
                    down:
                        printf("sym down\n");
                        if (fmenu) {
                            (num == 3) ? num = 0 : num++;
                            print_menu_opts(global, num);
                        }
                        if (fmplay) {
                            (nup == 4) ? nup = 0 : nup++;
                            print_play_opts(global, nup);
                        }
                        if (fsettings) {
                            (nus == 3) ? nus = 0 : nus++;
                            print_settings_opts(global, nus);
                        }
                        if (fmreplay) {
                            (global->game.indexOfReplayFile == global->game.maxFiles - 2) ? global->game.indexOfReplayFile = 0 : global->game.indexOfReplayFile++;
                            print_files(global, global->game.indexOfReplayFile, global->game.maxFiles);
                        }
                        if (fchmusic) {
                            (global->audio.currentMusic == 5) ? global->audio.currentMusic = 0
                                                              : global->audio.currentMusic++;
                            printmusicfiles(global, global->audio.currentMusic);
                        }
                        if (fchserv) {
                            (nuch == 5) ? nuch = 0 : nuch++;
                            chooseClientMenu(global->net.clientList, nuch);
                        }
                        break;
                    case SDLK_LEFT:
                    left:
                        printf("sym left\n '%s'\n", global->net.player1ps);
                        if ((fplay && global->net.isLocal && !global->game.ended) ||
                            (fplay && global->net.isServer && global->game.joueur == 1) ||
                            (fplay && global->net.isClient && global->game.joueur == 2)) {
                            (nuc == 0) ? nuc = 6 : nuc--;
                            printf("sym left : nuc = %d\n", nuc);
                            loadTableau(global);
                            SDL_Delay(10);
                            printChooseArrow(global, nuc);
                        }
                        break;
                    case SDLK_RIGHT:
                    right:
                        printf("sym right\n");
                        if ((fplay && global->net.isLocal && !global->game.ended) ||
                            (fplay && global->net.isServer && global->game.joueur == 1) ||
                            (fplay && global->net.isClient && global->game.joueur == 2)) {
                            (nuc == 6) ? nuc = 0 : nuc++;
                            printf("sym right : nuc = %d\n", nuc);
                            loadTableau(global);
                            SDL_Delay(10);
                            printChooseArrow(global, nuc);
                        }
                        break;
                    case SDLK_ESCAPE:
                    escape:
                        if (fmenu) {
                            quit = SDL_TRUE;
                        } else if (fsettings) {
                            fmenu = 1;
                            fsettings = 0;
                            print_menu_opts(global, num);
                        } else if (fmreplay) {
                            fmenu = 1;
                            fmreplay = 0;
                            print_menu_opts(global, num);
                        } else if (fmplay) {
                            fmenu = 1;
                            fmplay = 0;
                            print_menu_opts(global, num);
                        } else if (fplay && global->net.isLocal) {
                            fmenu = 1;
                            fplay = 0;
                            global->net.isLocal = 0;
                            if (!global->game.ended) {
                                fclose(global->game.replayFile);
                                remove(global->ui.filename);
                                printf("File deleted.\n");
                            }
                            print_menu_opts(global, num);
                        } else if (fconfig) {
                            quit = SDL_TRUE;
                        } else if (fchmusic) {
                            fsettings = 1;
                            fchmusic = 0;
                            print_settings_opts(global, nus);
                        } else if (global->net.isServer) {
                            fmenu = 1;
                            global->net.isServer = 0;
                            SDLNet_TCP_Close(global->net.tcpSocket);
                            print_menu_opts(global, num);
                        } else if (global->net.isClient) {
                            fmenu = 1;
                            global->net.isClient = 0;
                            SDLNet_TCP_Close(global->net.tcpSocket);
                            print_menu_opts(global, num);
                        } else if (freplay) {
                            fmreplay = 1;
                            freplay = 0;
                            SDL_RenderClear(global->app.renderer);
                            print_replay_title(global);
                            global->game.maxFiles = printreplayfiles(global);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (fccolor) {
                            fccolor = 0;
                            fsettings = 1;
                            char text[20];
                            char text2[20];
                            char text3[20];
                            char text4[20];
                            strcpy(text, "Red:");
                            strcpy(text2, "Green:");
                            strcpy(text3, "Blue:");
                            strcpy(text4, "Alpha:");
                            char num[4];
                            sprintf(num, "%d", colorR);
                            strcat(text, num);
                            sprintf(num, "%d", colorG);
                            strcat(text2, num);
                            sprintf(num, "%d", colorB);
                            strcat(text3, num);
                            sprintf(num, "%d", colorA);
                            strcat(text4, num);
                            replacer(RED, text);
                            replacer(GREEN, text2);
                            replacer(BLUE, text3);
                            replacer(ALPHA, text4);
                            print_settings_opts(global, nus);
                        } else if (global->game.ended) {
                            global->game.ended = 0;
                            fplay = 0;
                            fmenu = 1;
                            global->net.isLocal = 0;
                            global->net.isServer = 0;
                            global->net.isClient = 0;
                            nuc = 0;
                            print_menu_opts(global, num);
                        }
                        break;
                    case SDLK_RETURN:
                    enter:
                        if (fconfig) {
                            char etet[70];
                            strcpy(etet, "Pseudo:");
                            strcat(etet, global->ui.inputText);
                            replacer(PSEUDO, etet);
                            fmenu = 1;
                            fconfig = 0;
                            print_menu_opts(global, num);
                            SDL_StopTextInput();
                        } else if (fmenu) {
                            printf("You selected : %s\n", global->game.menuOpts[num]); // A enlever
                            switch (num) {
                                case 0:
                                    fmenu = 0;
                                    fmplay = 1;
                                    print_play_opts(global, nup);
                                    broadcastPlayerInfo(global->net.player1ps, "255.255.255.255");
                                    break;
                                case 1:
                                    fmreplay = 1;
                                    fmenu = 0;
                                    SDL_RenderClear(global->app.renderer);
                                    print_replay_title(global);
                                    global->game.maxFiles = printreplayfiles(global);
                                    SDL_RenderPresent(global->app.renderer);
                                    break;
                                case 2:
                                    fmenu = 0;
                                    fsettings = 1;
                                    num = 0;
                                    print_settings_opts(global, nus);
                                    break;
                                case 3:
                                    goto Quit;
                                    break;
                                default:
                                    break;
                            }
                        } else if (fsettings) {
                            printf("You selected : %s\n", global->game.settingsOpts[nus]); // A enlever
                            switch (nus) {
                                case 0:
                                    fsettings = 0;
                                    fccolor = 1;
                                    print_bg(global);
                                    print_color(global);
                                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Changement de Couleur",
                                                             "Appuyez sur Echap pour quitter.", NULL);
                                    break;
                                case 1:
                                    fsettings = 0;
                                    fconfig = 1;
                                    SDL_StartTextInput();
                                    print_pseudo_maker(global, " ");
                                    break;
                                case 2:
                                    fsettings = 0;
                                    fchmusic = 1;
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
                                    fmenu = 1;
                                    fsettings = 0;
                                    nus = 0;
                                    print_menu_opts(global, num);
                                    break;
                                default:
                                    break;
                            }
                        } else if (fmplay) {
                            printf("You selected : %s\n", global->game.playOpts[nup]); // A enlever
                            switch (nup) {
                                case 0:
                                    fmplay = 0;
                                    global->net.isServer = 1;
                                    print_bg(global);
                                    printText(global->app.font, global->app.renderer, white_color, "Votre IP est :",
                                              &rect,
                                              black_color);
                                    printText(global->app.font, global->app.renderer, white_color, get_ip(), &recte,
                                              black_color);
                                    printText(global->app.font, global->app.renderer, white_color,
                                              "Donnez cette adresse IP à votre adversaire !", &rectt, black_color);
                                    SDL_RenderPresent(global->app.renderer);
                                    global->net.tcpSocket = createServer();
                                    fplay = 1;
                                    SDL_RenderClear(global->app.renderer);
                                    createTab(global);
                                    createReplay(global);
                                    createTableau(global);
                                    loadTableau(global);
                                    break;
                                case 1:
                                    SDL_StartTextInput();
                                    fmplay = 0;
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
                                    fmplay = 0;
                                    nup = 0;
                                    fplay = 1;
                                    global->net.isLocal = 1;
                                    createReplay(global);
                                    createTableau(global);
                                    print_turn(global);
                                    break;
                                case 3:
                                    fmplay = 0;
                                    fchserv = 1;
                                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Recherche de serveurs",
                                                             "La fonction avait pour but d'effectuer une recherche asynchrone de joueurs. Une fois les joueurs trouvés, elle affichait une liste de ces mêmes joueurs.\n Il fallait ensuite choisir la personne avec qui l'on voulait jouer, pour que celle-ci ne reçoive une notification de demande de connexion, qu'elle devait accepter, ou non, si elle voulait jouer.\n Cette fonction n'est pas réalisable en C, mais on a commencé à la réaliser.",
                                                             NULL);
                                    char **tab = listenForBroadcasts(global);
                                    printClientMenu(tab, global);
                                    break;
                                case 4:
                                    fmenu = 1;
                                    fmplay = 0;
                                    nup = 0;
                                    print_menu_opts(global, num);
                                    break;
                                default:
                                    break;
                            }
                        } else if (fplay && global->net.isLocal && !global->game.ended) {
                            SDL_RenderClear(global->app.renderer);
                            loadTableau(global);
                            SDL_Delay(50);
                            InsertCoin(global, nuc);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (global->game.ended) {
                            global->game.ended = 0;
                            fplay = 0;
                            fmenu = 1;
                            global->net.isLocal = 0;
                            nuc = 0;
                            global->game.joueur = 1;
                            closereplay(global);
                            createTab(global);
                            print_menu_opts(global, num);
                        } else if (fmreplay) {
                            replayGame(global);
                            createTab(global);
                            fmreplay = 0;
                            fmenu = 1;
                        } else if (fchmusic) {
                            launchMusic(global);
                            if (global->audio.autoMode) {
                                replacer(LOOP, "All:1");
                            } else {
                                replacer(LOOP, "All:0");
                            }
                            fchmusic = 0;
                            fsettings = 1;
                            print_settings_opts(global, nus);
                        } else if (global->net.isClient && !fplay) {
                            printf("Trying to connect to server...\n");
                            SDL_StopTextInput();
                            char *ip = global->ui.inputText;
                            printf("IP : %s\n", ip);
                            global->net.tcpSocket = createClient(ip);
                            fplay = 1;
                            SDL_RenderClear(global->app.renderer);
                            createTab(global);
                            createReplay(global);
                            createTableau(global);
                            loadTableau(global);
                            print_turn(global);
                        } else if (global->net.isClient && fplay && !global->game.ended &&
                                   global->game.joueur == 2) // clientText turn -> serveur
                        {
                            SDL_RenderClear(global->app.renderer);
                            loadTableau(global);
                            SDL_Delay(10);
                            sendMove(global, nuc);
                            InsertCoin(global, nuc);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (global->net.isServer && fplay && !global->game.ended && global->game.joueur == 1) {
                            SDL_RenderClear(global->app.renderer);
                            loadTableau(global);
                            SDL_Delay(10);
                            sendMove(global, nuc);
                            InsertCoin(global, nuc);
                            SDL_RenderPresent(global->app.renderer);
                        } else if (global->ui.adv && global->ui.needEnter) {
                            global->ui.needEnter = false;
                        } else if (fchserv) {
                            printf("You selected : %s\n", global->net.clientList[nuch]); // A enlever
                            char *ip = global->net.clientList[nuch];
                            printf("IP : %s\n", ip);
                            global->net.tcpSocket = createClient(ip);
                            fplay = 1;
                            fchserv = 0;
                            SDL_RenderClear(global->app.renderer);
                            createTab(global);
                            createReplay(global);
                            createTableau(global);
                            loadTableau(global);
                            print_turn(global);
                        }
                        break;
                    case SDLK_m:
                        // mute musicText and all sounds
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
                        // pause musicText
                        if (Mix_PausedMusic() == 1) {
                            Mix_ResumeMusic();
                        } else {
                            Mix_PauseMusic();
                        }
                        break;
                    }
                    case SDLK_a:
                        // loopText through musicText
                        printf("aaaaa\n");
                        if (fchmusic) {
                            printmusicfiles(global, global->audio.currentMusic);
                            global->audio.loop = 0;
                            global->audio.autoMode = 1;
                            Mix_HookMusicFinished(musicFinishedCallback(global));
                        }
                        break;
                    case SDLK_l:
                        printf("lllll\n");
                        // auto playText musicText
                        if (fchmusic) {
                            printmusicfiles(global, global->audio.currentMusic);
                            Mix_PlayMusic(global->audio.currentMusicMixMusic, -1);
                            global->audio.autoMode = 0;
                            global->audio.loop = 1;
                        }
                        break;
                    case SDLK_PLUS:
                    case SDLK_KP_PLUS:
                        if (Mix_VolumeMusic(-1) < 128) {
                            Mix_VolumeMusic(Mix_VolumeMusic(-1) + 2);
                        }
                        break;
                    case SDLK_MINUS:
                    case SDLK_KP_MINUS:
                        if (Mix_VolumeMusic(-1) > 0) {
                            Mix_VolumeMusic(Mix_VolumeMusic(-1) - 2);
                        }
                        break;
                    default:
                        break;
                }
            }
        } else if (event.type == SDL_WINDOWEVENT) {
            switch (event.window.event) {
                case SDL_WINDOWEVENT_RESIZED:
                    SDL_Log("Window %d resized to %dx%d",
                            event.window.windowID, event.window.data1,
                            event.window.data2);
                    resized = SDL_TRUE;
                    break;
                case SDL_WINDOWEVENT_SIZE_CHANGED:
                    SDL_Log("Window %d size changed to %dx%d",
                            event.window.windowID, event.window.data1,
                            event.window.data2);
                    resized = SDL_TRUE;
                    break;
            }
            if (resized) {
                resized = SDL_FALSE;
                reprint(global->app.renderer);
            }
        } else if (event.type == SDL_MOUSEMOTION) {
            const SDL_Point pt = {event.motion.x, event.motion.y};
            if (fccolor) {
                if (SDL_PointInRect(&pt, &hcolor_rect) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - color_rect.x);
                    global->ui.color_slider_value = (fx / ((float) color_rect.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 1! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value * 100.0f));
                    global->ui.color_knob1.x = pt.x - (global->ui.color_knob1.w / 2);
                    global->ui.color_knob1.x = SDL_max(global->ui.color_knob1.x, color_rect.x);
                    global->ui.color_knob1.x = SDL_min(global->ui.color_knob1.x,
                                                       (color_rect.x + color_rect.w) - global->ui.color_knob1.w);
                } else if (SDL_PointInRect(&pt, &hcolor_rect2) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - color_rect2.x);
                    global->ui.color_slider_value2 = (fx / ((float) color_rect2.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 2 ! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value2 * 100.0f));
                    global->ui.color_knob2.x = pt.x - (global->ui.color_knob2.w / 2);
                    global->ui.color_knob2.x = SDL_max(global->ui.color_knob2.x, color_rect2.x);
                    global->ui.color_knob2.x = SDL_min(global->ui.color_knob2.x,
                                                       (color_rect2.x + color_rect2.w) - global->ui.color_knob2.w);
                } else if (SDL_PointInRect(&pt, &hcolor_rect3) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - color_rect3.x);
                    global->ui.color_slider_value3 = (fx / ((float) color_rect3.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 3! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value3 * 100.0f));
                    global->ui.color_knob3.x = pt.x - (global->ui.color_knob3.w / 2);
                    global->ui.color_knob3.x = SDL_max(global->ui.color_knob3.x, color_rect3.x);
                    global->ui.color_knob3.x = SDL_min(global->ui.color_knob3.x,
                                                       (color_rect3.x + color_rect3.w) - global->ui.color_knob3.w);
                } else if (SDL_PointInRect(&pt, &hcolor_rect4) && (event.motion.state & SDL_BUTTON_LMASK)) {
                    const float fx = (float) (pt.x - color_rect4.x);
                    global->ui.color_slider_value4 = (fx / ((float) color_rect4.w)); // a value between 0.0f and 1.0f
                    printf("SLIDING 4! At %dx%d (%d percent)\n", pt.x, pt.y,
                           (int) SDL_round(global->ui.color_slider_value4 * 100.0f));
                    global->ui.color_knob4.x = pt.x - (global->ui.color_knob4.w / 2);
                    global->ui.color_knob4.x = SDL_max(global->ui.color_knob4.x, color_rect4.x);
                    global->ui.color_knob4.x = SDL_min(global->ui.color_knob4.x,
                                                       (color_rect4.x + color_rect4.w) - global->ui.color_knob4.w);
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
                if (fconfig) {
                    setWindowColor(global->app.renderer, black_color);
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
                if (fconfig) {
                    setWindowColor(global->app.renderer, black_color);
                    print_pseudo_maker(global, " ");
                }
                if (global->net.isClient) {
                    print_bg(global);
                    print_ip_renderer(global, " ");
                }
            }
        }
        if (fplay && !global->game.ended && (global->net.isClient || global->net.isServer)) {
            print_turn(global);
            if (global->net.isClient && global->game.joueur == 1) {
                int ec = receiveMove(global);
                SDL_RenderClear(global->app.renderer);
                printTab(global);
                loadTableau(global);
                InsertCoin(global);
                SDL_RenderPresent(global->app.renderer);
            } else if (global->net.isServer && global->game.joueur == 2) {
                int ec = receiveMove(global);
                SDL_RenderClear(global->app.renderer);
                printTab(global);
                loadTableau(global);
                InsertCoin(global);
                SDL_RenderPresent(global->app.renderer);
            }
        }

        if (controller) {
            float x = (float) SDL_GameControllerGetAxis(controller,
                                                        SDL_CONTROLLER_AXIS_LEFTX) /
                      (float) INT16_MAX;
            float y = (float) SDL_GameControllerGetAxis(controller,
                                                        SDL_CONTROLLER_AXIS_LEFTY) /
                      (float) INT16_MAX;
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
    statut = EXIT_SUCCESS;
    SDL_StopTextInput();

/* On libère toutes nos ressources ici et on fait notre return*/
    Quit:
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
    return statut;
}
