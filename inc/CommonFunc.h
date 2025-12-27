#pragma once
#ifndef COMMON_FUNCTION_H
#define COMMON_FUNCTION_H

#include "TextObject.h"
#include "ImgObject.h"
#include <iostream>
#include <Windows.h>
#include <SDL.h>
#include <SDL_mixer.h>


using namespace std;


static SDL_Window* g_window = NULL;
static SDL_Renderer* g_screen = NULL;
static SDL_Event g_event;

// define players
#define EMPTY 0
#define X 1
#define O 2
#define N 3
// define game states
#define RUNNING 0
#define X_WIN 1
#define O_WIN 2
#define TIE 3
// define choices
#define ONE_PLAYER 0
#define ONE_PLAYER_EASY 3
#define ONE_PLAYER_HARD 4
#define PLAY_AGAIN 0
#define TWO_PLAYER 1
#define MENU 1
#define EXIT 2

// Screen 
#define SCREEN_WIDTH 600
const int SCREEN_HEIGHT = 600;
const int SCREEN_BPP = 32;
#define CELLWIDTH 200

#define ARROW_WIDTH 70
#define ARROW_HEIGHT 50


const SDL_Color RED_COLOR = { 255, 0, 0 };
const SDL_Color BLUE_COLOR = { 0, 0, 255 };
const SDL_Color WHITE_COLOR = { 255, 255, 255 };
const SDL_Color BLACK_COLOR = { 0, 0, 0 };
const SDL_Color GREY_COLOR = { 100, 100, 100 };
const SDL_Color GRID_COLOR = { 40, 40, 40 };

struct Game {
    int board[N][N];
    int player;
    int state;
    pair<int, int> cur_move;
};

int game_start(Game& game);

int difficulty(Game& game);

bool InitData();

bool loadMenu();

bool loadStartBackground();

bool loadBackground();

void close();

int CheckSelect(int xm, int ym, const Text* choice);

bool check_select(int xm, int ym, int x, int y, int w, int h);

void new_game( Game& game);

void draw_board();

void click_on_cell(Game& game, SDL_Renderer* render, int x, int y);

bool loadX();

bool loadO();

bool loadArrow();

void switch_player(Game& game);

void draw_cells(int board[N][N], int i, int j);

int check_win(int board[N][N], pair<int, int> cur_move);

int check_empty(int board[N][N]);

int game_state(SDL_Renderer* render, Game& game, int mode);

void X_Win(TTF_Font* x_font);

void O_Win(TTF_Font* o_font);

void Tie(TTF_Font* tie_font);

void reset_game(Game& game);

int game_menu(void);

#endif