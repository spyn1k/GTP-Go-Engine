#include <stdio.h> 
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

//print board for gtp
void print_board()
{
	int i, j;
	//letters for cols 
	char cols[] = "ABCDEFGHJKLMNOPQRST";

	printf("=\n"); //gtp start response

	//print rows top to bottom
	for (int i = N -1; i >= 0; i--)
	{
		printf("%2d", i + 1); //print row num
		
		for (j = 0; j < N; j++)
		{
			printf(" "); //space between stones

			if (board[i][j] == BLACK)
			{
				printf("X");
			}
			else if (board[i][j] == WHITE)
			{
				printf("O");
			}
			else
			{
				printf(".");
			}
		}
		printf(" %d\n", i + 1); //row num on right
	}

	//print col letters at vottom
	printf("  ");
	for (i = 0; i < N; i++)
	{
		printf(" %c", cols[i]);
	}
	printf("\n\n"); //gtp required empty line
}
		













