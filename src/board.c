#include "board.h"

//actual memory alloc for board
int board[N][N];

//make board empty
void clear_board()
{
	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < N; j++)
		{
			board[i][j] = EMPTY;
		}
	}
}

//safety check to prevent out of bounds
int is_on_board(int r, int c)
{
	return r >= 0 && r < N && c >= 0 && c < N;
}
