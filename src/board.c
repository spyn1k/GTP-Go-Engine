/*
 * File: board.c
 * Implementation of board logic
 * The program handles stone placement, coordinate conversion,
 * capturing logic (liberties) and move generation
 */

#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include <ctype.h> 

//actual memory alloc for board
int board[N][N];
int visited[N][N];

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

/*CAPTURE LOGIC*/

//count liberties
int has_liberties(int r, int c, int color)
{
	if (!is_on_board(r, c)) return 0;

	if (board[r][c] == EMPTY) return 1;//we found empty spot
	
	if(board[r][c] != color) return 0; //if this is an opponent stone it blocks us

	if (visited[r][c]) return 0; //if already visited ignore
	
	visited[r][c] = 1;

	//check all 4 directions recursivly
	if (has_liberties(r + 1, c, color)) return 1;
	if (has_liberties(r - 1, c, color)) return 1;
	if (has_liberties(r, c + 1, color)) return 1;
	if (has_liberties(r, c - 1, color)) return 1;

	return 0;
}

//remove a captured group
void remove_group(int r, int c, int color)
{
	if (!is_on_board(r, c)) return;
	if (board[r][c] != color) return;

	board[r][c] = EMPTY; //remove stone
	
	//remove and its neightbors
	remove_group(r + 1, c, color);
	remove_group(r - 1, c, color);
	remove_group(r, c + 1, color);
	remove_group(r, c - 1, color);
}

//helper to reset visited array
void clear_visited()
{
	int i, j;

	for (i = 0; i < N; i++)
	{
		for (j = 0; j < N; j++)
		{
			visited[i][j] = 0;
		}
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

	int opponent = (color == BLACK) ? WHITE : BLACK;

	//check neightbors
	int neightbors[4][2] = { {r + 1, c},  //down
				 {r - 1, c},  //up
				 {r, c + 1},  //right
				 {r, c - 1} }; //left
	
	for (int i = 0; i < 4; i++)
	{
		int nr = neightbors[i][0];
		int nc = neightbors[i][1];

		//check if neighbor is enemy
		if (is_on_board(nr, nc) && board[nr][nc] == opponent)
		{
			clear_visited(); //reset visited array before checking

			if (!has_liberties(nr, nc, opponent)) //if enemy group has no spaces left kill it
			{
				remove_group(nr, nc, opponent);
			}
		}
	}

	//Kamikaze check (illegal move if i kill myself
	//reset visited again
	clear_visited();

	//if new stones has no liberties then it is suicide
	if (!has_liberties(r, c, color))
	{
		board[r][c] = EMPTY; //undo the move
		return 0;
	}


	return 1;
}

//try to gen a random move
int gen_move(int color, int *r, int *c)
{
	int try_count;

	//try 100 times to find a rand spot
	for(try_count =0; try_count < 100; try_count++)
	{
		int rr = rand() % N;
		int cc = rand() % N;

		//try to play there
		//occupied or suicide
		if (play_move(color, rr, cc))
		{
			*r = rr;
			*c = cc;
			return 1; //success
		}
	}
	//if we cant find a move then pass
	return 0;
}













