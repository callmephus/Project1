#pragma once
#ifndef ONE_PLAYER_H
#define ONE_PLAYER_H
#include "CommonFunc.h"

void bot_move(Game& game, int choice);

int empty_cells(int board[N][N]);

int minimax(Game& game, bool ismax, int deep, int alpha, int beta);

void FindBestMove(Game& game);


#endif