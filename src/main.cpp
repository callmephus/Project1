#include <iostream>
#include "ImgObject.h"

#include "CommonFunc.h"
#include "OnePlayer.h"
#undef main

using namespace std;


int main(int argc, char* argv[]) {
	Mix_Chunk* sound = nullptr;
	if (InitData() == false) {
		return -1;
	}
	sound = Mix_LoadWAV("sound/tap_sound.wav");
	bool isQuit = false;
	Game game;
    int choice = game_start(game);
    SDL_Event e;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            game.board[i][j] = EMPTY;
        }
    }
    while (choice != EXIT) {
        while (SDL_PollEvent(&e)) {
            switch (e.type) {
            case SDL_QUIT:
                choice = EXIT;
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (game.board[e.button.x / CELLWIDTH][e.button.y / CELLWIDTH] == EMPTY) {
                    Mix_PlayChannel(-1, sound, 0);
                    click_on_cell(game, g_screen, e.button.x / CELLWIDTH, e.button.y / CELLWIDTH);
                    game.state = check_win(game.board, game.cur_move);
                    if (game.state != RUNNING) {
                        choice = game_state(g_screen, game, choice);
                        continue;
                    }
                    if ((choice == ONE_PLAYER_EASY) || (choice == ONE_PLAYER_HARD)) {       
                        bot_move(game, choice);
                        game.state = check_win(game.board, game.cur_move);
                        if (game.state != RUNNING)
                            choice = game_state(g_screen, game, choice);
                    }
                }
                break;
            case SDL_KEYDOWN:
                switch (e.key.keysym.sym) {
                case SDLK_r:
                    new_game(game);
                    break;
                case SDLK_ESCAPE:
                    choice = EXIT;
                    break;
                }
            default: {}
            }
        }
    }
	close();
	return 0;
}