/*
 * File board.h
 * It is the header file containing board constants, 
 * function prototypes, and game definitions
 */

#ifndef BOARD_H
#define BOARD_H

//board dimensions 19x19
#define N 19

//cell states
#define EMPTY 0
#define BLACK 1
#define WHITE 2

//the board itself
//extern means it is defined in .c file
extern int board[N][N];

//function prototypes
void clear_board();
int is_on_board(int r, int c);
void print_board();

int parse_coord(const char *coord, int *r, int *c);
void coord_to_str(int r, int c, char *buffer);

int play_move(int color, int r, int c);
int gen_move(int color, int *r, int *c); //choose random move (1 if found 0 if not)

#endif
