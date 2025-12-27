#include "OnePlayer.h"


void bot_move(Game& game, int choice) {
	int x = game.cur_move.first, y = game.cur_move.second;

	// easy mode
	if (choice == ONE_PLAYER_EASY) {
		srand(time(NULL));
		int dx, dy;
		int empty = empty_cells(game.board);
		if ((empty == 4) || (empty == 2)) {
			for (int i = 0; i < N; i++) {
				for (int j = 0; j < N; j++) {
					if (game.board[i][j] == EMPTY) {
						click_on_cell(game, g_screen, i, j);
						return;
					}
				}
			}
		}
		dx = rand() % 3 - 1;
		dy = rand() % 3 - 1;
		while (((game.board[x + dx][y + dy] != EMPTY)
			|| (x + dx >= N) || (y + dy >= N) || (x + dx < 0) || (y + dy < 0))) {
			dx = rand() % 3 - 1;
			dy = rand() % 3 - 1;
		}
		click_on_cell(game, g_screen, x + dx, y + dy);
	}

	// hard mode
	else {
		if (empty_cells(game.board) == N * N - 1) {
			if ((x == 1) && (y == 1)) click_on_cell(game, g_screen, 0, 0);
			else click_on_cell(game, g_screen, 1, 1);
			return;
		}
		else {
			for (int i = 0; i < N; i++) {
				for (int j = 0; j < N; j++) {
					if (game.board[i][j] == EMPTY) {
						game.cur_move = { i, j };
						game.board[i][j] = O;
						if (check_win(game.board, game.cur_move) == O_WIN) {
							game.board[i][j] = EMPTY;
							click_on_cell(game, g_screen, i, j);
							return;
						}
						game.board[i][j] = X;
						if (check_win(game.board, game.cur_move) == X_WIN) {
							game.board[i][j] = EMPTY;
							click_on_cell(game, g_screen, i, j);
							return;
						}
						game.board[i][j] = EMPTY;
					}
				}
			}
			FindBestMove(game);
			click_on_cell(game, g_screen, game.cur_move.first, game.cur_move.second);
		}
	}
}


int minimax(Game& game, bool ismax, int deep, int alpha, int beta) {
	int score = check_win(game.board, game.cur_move);
	if (score == X_WIN) return -1;
	if (score == O_WIN) return 1;
	if (score == TIE) return 0;
	if (ismax) {
		int best = -1000;
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < N; j++) {
				if (game.board[i][j] == EMPTY) {
					game.board[i][j] = O;
					game.cur_move = { i, j };
					best = max(best, minimax(game, false, deep + 1, alpha, beta));
					game.board[i][j] = EMPTY;
					alpha = max(best, alpha);
					if (beta <= alpha) return best;
				}
			}
		}
		return best;
	}
	else {
		int best = 10000;
		for (int i = 0; i < N; i++) {
			for (int j = 0; j < N; j++) {
				if (game.board[i][j] == EMPTY) {
					game.board[i][j] = X;
					game.cur_move = { i, j };
					best = min(best, minimax(game, true, deep + 1, alpha, beta));
					game.board[i][j] = EMPTY;
					beta = min(best, beta);
					if (beta <= alpha) return best;
				}
			}
		}
		return best;
	}
}

void FindBestMove(Game& game) {
	game.cur_move = {-1, -1};
	int bestMove = -1000;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (game.board[i][j] == EMPTY) {
				game.board[i][j] = O;
				int moveVal = minimax(game, false, 0, -1000, 1000);
				game.board[i][j] = EMPTY;
				if (moveVal > bestMove) {
					bestMove = moveVal;
					game.cur_move = { i, j };
				}
			}
		}
	}
}

int empty_cells(int board[N][N]) {
	int count = 0;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (board[i][j] == EMPTY) count++;
		}
	}
	return count;
}