//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_NETWORK_H
#define CPADROL_NETWORK_H

#include "SDL2/SDL_net.h"
#include <stdbool.h>
#include <stdio.h>


const char *get_ip();

TCPsocket createServer(Global * global);
TCPsocket createClient(const char *ip, Global * global);

void sendMove(Global * global, int move);
int receiveMove(Global * global);

void sendSize(Global* global);
int receiveSize(Global* global);

void sendPseudo(Global* global, int len);
void receivePseudo(Global* global, int len);

void listenForBroadcasts(Global * global);
void broadcastPlayerInfo(const char *player1ps, const char *ip);

void createReplay(Global* global);

#endif //CPADROL_NETWORK_H
