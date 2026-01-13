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

#endif
