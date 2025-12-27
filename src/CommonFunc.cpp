#include <iostream>
#include "CommonFunc.h"
#include "OnePlayer.h"


using namespace std;

ImgObject g_background;
ImgObject g_startbackground;
ImgObject g_menu;
ImgObject g_X;
ImgObject g_O;
ImgObject g_arrow;
	
int game_start(Game& game) {
	if ((loadStartBackground() == false) || (loadMenu() == false) || loadX() == false || loadO() == false || (loadBackground() == false) ||(loadArrow() == false))
 		return -1;
	
	SDL_SetRenderDrawColor(g_screen, RENDERER_DRAW, RENDERER_DRAW, RENDERER_DRAW, RENDERER_DRAW);
	SDL_RenderClear(g_screen);
	g_startbackground.Render(g_screen);


	TTF_Font* title_font = TTF_OpenFont("font/MangataItalic-OVag3.ttf", 72);
	TTF_Font* choice_font = TTF_OpenFont("font/MangataRegular-ZVBaK.ttf", 40);
	Text title; 
	title.set_Text("Co Caro", WHITE_COLOR, SCREEN_WIDTH / 8, 100, SCREEN_WIDTH * 3 / 4, 100);
	title.create_Text_texture(title_font, g_screen);
	Text choices[3];
	choices[0].set_Text("One Player", WHITE_COLOR, SCREEN_WIDTH * 3 / 8, 250, SCREEN_WIDTH / 4, 48);
	choices[1].set_Text("Two Player", WHITE_COLOR, SCREEN_WIDTH * 3 / 8, 350, SCREEN_WIDTH / 4, 48);
	choices[2].set_Text("Exit", WHITE_COLOR, SCREEN_WIDTH * 7 / 16, 450, SCREEN_WIDTH / 8, 48);
	for (int i = 0;i < 3;i++) {
		choices[i].create_Text_texture(choice_font, g_screen);
	}

	SDL_RenderPresent(g_screen);
	SDL_Event e;
	while (true) {
		while (SDL_PollEvent(&e)) {
			SDL_Delay(100);
			if (e.type == SDL_MOUSEBUTTONDOWN) {
				int xm = e.button.x, ym = e.button.y;
				for (int i = 0;i < 3;i++) {
					if (CheckSelect(xm, ym, &choices[i])) {
						if (i == ONE_PLAYER) {
							SDL_RenderClear(g_screen);
							g_startbackground.Render(g_screen);
							g_arrow.Render(g_screen);
							SDL_RenderPresent(g_screen);
							return difficulty(game);
						}
						if (i == TWO_PLAYER) {
							new_game(game);
						}
						return i;
					}
				}
			}
			else if (e.type == SDL_QUIT)
				return EXIT;
		}
	}

	return 0;
}

int difficulty(Game& game) {
	TTF_Font* choice_font = TTF_OpenFont("font/MangataRegular-ZVBaK.ttf", 40);
	Text choices[3];
	choices[0].set_Text("EASY", WHITE_COLOR, SCREEN_WIDTH * 3 / 8, 250, SCREEN_WIDTH / 4, 48);
	choices[1].set_Text("HARD", WHITE_COLOR, SCREEN_WIDTH * 3 / 8, 350, SCREEN_WIDTH / 4, 48);
	choices[2].set_Text("Exit", WHITE_COLOR, SCREEN_WIDTH * 7 / 16, 450, SCREEN_WIDTH / 8, 48);
	for (int i = 0;i < 3;i++)
		choices[i].create_Text_texture(choice_font, g_screen);
	SDL_RenderPresent(g_screen);
	SDL_Event e;
	while (true) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_MOUSEBUTTONDOWN) {
				int xm = e.button.x;
				int ym = e.button.y;
				if (check_select(xm, ym, 10, 20, ARROW_WIDTH, ARROW_HEIGHT))
					return game_start(game);
				for (int i = 0; i < 3; i++) {
					if (CheckSelect(xm, ym, &choices[i])) {
						if (i == 2) return i;
						else {
							new_game(game);
							if (i == 0) return ONE_PLAYER_EASY;
							else 
							return ONE_PLAYER_HARD;
						}
					}
				}
			}else if (e.type == SDL_QUIT)
				return EXIT;
		}
	}
}

bool InitData() {
	bool success = true;
	int ret = SDL_Init(SDL_INIT_EVERYTHING);
	int rettf = TTF_Init();
	if (ret < 0 || rettf < 0)
		return false;
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1"); 

	g_window = SDL_CreateWindow("Game co caro 3x3",
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		SCREEN_WIDTH,
		SCREEN_HEIGHT,
		SDL_WINDOW_SHOWN);
	if (g_window == NULL)
		success = false;
	else {
		g_screen = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_ACCELERATED);
		if (g_screen == NULL)
			success = false;
		else {
			SDL_SetRenderDrawColor(g_screen, RENDERER_DRAW, RENDERER_DRAW, RENDERER_DRAW, RENDERER_DRAW);
			int imgFlag = IMG_INIT_JPG | IMG_INIT_PNG;
			if (!(IMG_Init(imgFlag) && imgFlag))
				success = false;
			if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
				cout << "Can't not initialize Mixer! SDL_mixer Error\n";
				success = false;
			}
		}
	}
	return success;
}

bool loadMenu() {
	bool ret = g_menu.LoadImg("image/menu.png", g_screen);
	if (ret == false) {
		return false;
	}
	SDL_Rect rect = g_menu.GetRect();
	g_menu.SetRect(30, 30, 540, 540);
	return true;
}

bool loadStartBackground() {
	bool ret = g_startbackground.LoadImg("image/start_menu.jpg", g_screen);
	if (ret == false) {
		return false;
	}
	g_startbackground.SetRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	return true;
}

bool loadX() {
	bool ret = g_X.LoadImg("image/X.png", g_screen);
	if (ret == false) {
		return false;
	}
	return true;
}

bool loadO() {
	bool ret = g_O.LoadImg("image/O.png", g_screen);
	if (ret == false) {
		return false;
	}
	return true;
}

bool loadBackground() {
	bool ret = g_background.LoadImg("image/background.jpg", g_screen);
	if (ret == false) {
		return false;
	}
	
	g_background.SetRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	return true;
}

bool loadArrow() {
	bool ret = g_arrow.LoadImg("image/arrow.png", g_screen);
	if (ret == false) {
		return false;
	}
	g_arrow.SetRect(10, 20, ARROW_WIDTH, ARROW_HEIGHT);
	return true;
}


void close() {
	g_background.Free();
	g_menu.Free();

	SDL_DestroyRenderer(g_screen);
	g_screen = NULL;
	SDL_DestroyWindow(g_window);
	g_window = NULL;

	IMG_Quit();
	SDL_Quit();

}

int CheckSelect(int xm, int ym, const Text* choice) {
	if ((xm > choice->x && xm < choice->x + choice->w) && (ym > choice->y && ym < choice->y + choice->h))
		return 1;
	return 0;
}

bool check_select(int xm, int ym, int x, int y, int w, int h) {
	if ((xm > x && xm < x + w) && (ym > y && ym < y + h))
		return true;
	return false;
}

void new_game(Game& game) {
	for (int i = 0;i < N;i++) {
		for (int j = 0;j < N;j++) game.board[i][j] = EMPTY;
	}
	game.player = X;
	game.state = RUNNING;
	g_background.Render(g_screen, NULL);
	draw_board();
	SDL_RenderPresent(g_screen);
}

void draw_board() {
	SDL_SetRenderDrawColor(g_screen, GRID_COLOR.r, GRID_COLOR.g, GRID_COLOR.b, 0);
	for (int i = 1;i < N;i++) {
			SDL_RenderDrawLine(g_screen, i  * CELLWIDTH , 0, i * CELLWIDTH, SCREEN_HEIGHT);
			SDL_RenderDrawLine(g_screen, 0, i * CELLWIDTH , SCREEN_HEIGHT, i * CELLWIDTH );
	}
}



void click_on_cell(Game& game, SDL_Renderer* render, int row, int col) {
	if(game.state == RUNNING ) {
		if (game.board[row][col] == EMPTY) {
			game.board[row][col] = game.player;
			draw_cells(game.board, row, col);
			SDL_RenderPresent(g_screen);
			game.cur_move = { row, col };
			switch_player(game);
		}
	}
}

void switch_player(Game& game) {
	if (game.player == X) game.player = O;
	else game.player = X;
}

void draw_cells(int board[N][N], int i, int j) {
	switch (board[i][j]) {
		case X:
			g_X.SetRect(i * CELLWIDTH, j * CELLWIDTH, CELLWIDTH, CELLWIDTH);
			g_X.Render(g_screen, NULL);
			break;
		case O:
			g_O.SetRect(i * CELLWIDTH, j * CELLWIDTH, CELLWIDTH, CELLWIDTH);
			g_O.Render(g_screen, NULL);
			break;
		default: {}
	}
}

int check_win(int board[N][N], pair<int, int> cur_move) {
	// ngang
	int count = 1;
	for (int i = cur_move.second - 1; i >= 0; i--) {
		if (board[cur_move.first][i] == board[cur_move.first][cur_move.second]) count++;
		else
			break;
	}
	for (int i = cur_move.second + 1; i < N; i++) {
		if (board[cur_move.first][i] == board[cur_move.first][cur_move.second]) count++;
		else
			break;
	}
	if (count == 3) return board[cur_move.first][cur_move.second];
	// doc
	count = 1;
	for (int i = cur_move.first - 1; i >= 0; i--) {
		if (board[i][cur_move.second] == board[cur_move.first][cur_move.second]) count++;
		else
			break;
	}
	for (int i = cur_move.first + 1; i < N; i++) {
		if (board[i][cur_move.second] == board[cur_move.first][cur_move.second]) count++;
		else
			break;
	}
	if (count == 3) return board[cur_move.first][cur_move.second];
	// cheo
	count = 1;
	for (int i = cur_move.second - 1; i >= 0; i--) {
		if (cur_move.first - (cur_move.second - i) < 0) break;
		if (board[cur_move.first - (cur_move.second - i)][i] == board[cur_move.first][cur_move.second]) count++;
		else break;
	}
	for (int i = cur_move.second + 1; i < N; i++) {
		if (cur_move.first + (i - cur_move.second) >= N) break;
		if (board[cur_move.first + (i - cur_move.second)][i] == board[cur_move.first][cur_move.second]) count++;
		else break;
	}
	if (count == 3) return board[cur_move.first][cur_move.second];

	count = 1;
	for (int i = cur_move.second - 1; i >= 0; i--) {
		if (cur_move.first + (cur_move.second - i) >= N) break;
		if (board[cur_move.first + (cur_move.second - i)][i] == board[cur_move.first][cur_move.second]) count++;
		else break;
	}
	for (int i = cur_move.second + 1; i < N; i++) {
		if (cur_move.first - (i - cur_move.second) < 0) break;
		if (board[cur_move.first - (i - cur_move.second)][i] == board[cur_move.first][cur_move.second]) count++;
		else break;
	}
	if (count == 3) return board[cur_move.first][cur_move.second];

	return check_empty(board);
}

int check_empty(int board[N][N]) {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (board[i][j] == EMPTY) {
				return RUNNING;
			}
		}
	}
	return TIE;
}

int game_state(SDL_Renderer* render, Game &game, int mode) {
	if (game.state == RUNNING) return mode;
	SDL_Delay(100);
	SDL_RenderClear(render);
	g_background.Render(g_screen);
	
	TTF_Font* state_font = TTF_OpenFont("font/MangataItalic-OVag3.ttf", 90);
	TTF_Font* tie_font = TTF_OpenFont("font/MangataRegular-ZVBaK.ttf", 90);
	
	if (game.state == X_WIN) {
		X_Win(state_font);
	}
	if (game.state == O_WIN) {
		O_Win(state_font);
	}
	if (game.state == TIE) {
		Tie(tie_font);
	}
	SDL_RenderPresent(g_screen);
	SDL_Delay(1500);
	
	int choice = game_menu();
	if (choice == PLAY_AGAIN) {
		reset_game(game);
		return mode;
	}
	else if (choice == MENU) choice = game_start(game);
	return choice;
}

void X_Win(TTF_Font* x_font) {
	Text x;
	x.set_Text("X WIN", RED_COLOR, SCREEN_WIDTH / 4, SCREEN_WIDTH / 2 - 50, SCREEN_WIDTH / 2, 100);
	x.create_Text_texture(x_font, g_screen);
	SDL_RenderPresent(g_screen);
}

void O_Win(TTF_Font* o_font) {
	Text x;
	x.set_Text("0 WIN", BLUE_COLOR, SCREEN_WIDTH / 4, SCREEN_WIDTH / 2 - 50, SCREEN_WIDTH / 2, 100);
	x.create_Text_texture(o_font, g_screen);
	SDL_RenderPresent(g_screen);
}

void Tie(TTF_Font* tie_font) {
	Text x;
	x.set_Text("TIE", GREY_COLOR, SCREEN_WIDTH / 4, SCREEN_WIDTH / 2 - 50, SCREEN_WIDTH / 2, 100);
	x.create_Text_texture(tie_font, g_screen);
	SDL_RenderPresent(g_screen);
}

void reset_game(Game& game) {
	SDL_Delay(500);
	SDL_RenderClear(g_screen);
	new_game(game);
}

int game_menu(void) {
	g_menu.Render(g_screen);
	TTF_Font* choice_font = TTF_OpenFont("font/MangataRegular-ZVBaK.ttf", 48);
	Text choices[3];
	choices[0].set_Text("Play again", WHITE_COLOR, SCREEN_WIDTH * 3 / 8, 150, SCREEN_WIDTH / 4, 60);
	choices[1].set_Text("Menu", WHITE_COLOR, SCREEN_WIDTH * 3 / 8, 300, SCREEN_WIDTH / 4, 60);
	choices[2].set_Text("Exit", WHITE_COLOR, SCREEN_WIDTH * 7 / 16, 450, SCREEN_WIDTH / 8, 60);
	for (int i = 0;i < 3;i++) {
		choices[i].create_Text_texture(choice_font, g_screen);
	}
	SDL_RenderPresent(g_screen);
	
	SDL_Event e;
	while (true) {
		while (SDL_PollEvent(&e)) {
			SDL_Delay(100);
			if (e.type == SDL_MOUSEBUTTONDOWN) {
				int xm = e.button.x, ym = e.button.y;
				for (int i = 0;i < 3;i++) {
					if (CheckSelect(xm, ym, &choices[i])) {
						return i;
					}
				}
			}
			else if (e.type == SDL_QUIT)
				return EXIT;
		}
	}
}

