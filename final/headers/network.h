//
// Created by Ylan on 26/12/2025.
//

#ifndef CPADROL_NETWORK_H
#define CPADROL_NETWORK_H

#include "SDL2/SDL_net.h"
#include <stdbool.h>
#include <stdio.h>


const char *get_ip();

TCPsocket createServer();
TCPsocket createClient(const char *ip);

void sendMove(TCPsocket socket, int move);
int receiveMove(TCPsocket socket);

void sendSize(TCPsocket socket, char *player1ps);
int receiveSize(TCPsocket socket);

void sendPseudo(TCPsocket socket, char *player1ps, int len);

char **listenForBroadcasts();
void broadcastPlayerInfo(const char *player1ps, const char *ip);

void createReplay(TCPsocket tcpsock, bool flocal, bool fserver, char *player1ps, char *player2ps, FILE *replayfile,
                  char *filename, int len);

#endif //CPADROL_NETWORK_H
