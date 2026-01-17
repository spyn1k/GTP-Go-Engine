#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include <ctype.h> 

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

//convert GTP coordinate to array indices (r,c)
//returns 1 if valid and 0 if not
int parse_coord(const char *coord, int *r, int *c)
{
	if (coord == NULL) return 0;

	//handle col (letter)
	char letter = toupper(coord[0]);
	if (letter < 'A' || letter > 'T' || letter == 'T') return 0;

	//adjust for missing 'I'
	int col = letter - 'A';
	if (letter > 'I') col--;

	//handle row (num)
	//skip the letter part to read num
	int row_gtp = atoi(coord + 1);

	//check for conversion error or zero
	if (row_gtp < 1) return 0;

	int row = row_gtp - 1; // convert 1-19 to 0-18
	
	if (!is_on_board(row, col)) return 0;

	*r = row;
	*c = col;
	return 1;
}

//turn indices back to string (2,2 -> C3)

void coord_to_str(int r, int c, char *buffer)
{
	if (!is_on_board(r, c))
	{
		//manual string copy
		buffer[0] = 'P';
		buffer[1] = 'A';
		buffer[2] = 'S';
		buffer[3] = 'S';
		buffer[4] = '\0';
		return ;
	}

	//find letter
	char letter = 'A' + c;
	if (letter >= 'I') letter++;

	//first char is the letter
	buffer[0] = letter;

	int num = r +1;

	//logic for num to str
	if (num < 10)
	{
		//for signle digit add ascci val of 0
		buffer[1] = '0' + num;
		buffer[2] = '\0'; //end string
	}
	else 
	{
		//double digit
		buffer[1] = '1';
		buffer[2] = '0' + (num - 10);
		buffer[3] = '\0'; //end string
	}
}
	
//place stone on board
int play_move(int color, int r, int c)
{
	//safety check
	if (!is_on_board(r,c)) return 0;

	//cant play on top of another stone
	if (board[r][c] != EMPTY) return 0;

	//place stone
	board[r][c] = color;

	/*capture logic here */

	return 1;
}













