/*
 * File: goteam.c
 * Author: ΣΠΥΡΙΔΩΝ ΝΙΚΟΛΑΚΟΠΟΥΛΟΣ
 * This is the main file where the program starts
 * Handles GTP (Go Text Protocol) commands and input parsing
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "board.h"

#define BUFFER_SIZE 256

int main()
{

	//seed random number gen
	srand(time(NULL));

	char buffer[BUFFER_SIZE];

	char *command;
	char *arg1;
	char *arg2;

	clear_board();

	//gtp protocol expects us to listen forever
	while (fgets(buffer, BUFFER_SIZE, stdin) != NULL)
	{
		//remove newline for strcmp
		buffer[strcspn(buffer, "\n")] = 0;

		//ignore empty inputs
		if (strlen(buffer) == 0) continue;

		command = buffer;
		arg1 = NULL;
		arg2 = NULL;

		int len = strlen(buffer);
		int args_found = 0;

		//loop through chars to find spaces
		for (int i =0; i < len; i++)
		{
			if (buffer[i] == ' ')
			{
				buffer[i] = '\0'; //cut string here

				//point to next char as start of arg
				if (args_found == 0)
				{
					arg1 = &buffer[i + 1];
					args_found++;
				}
				else if (args_found == 1)
				{
					arg2 = &buffer[i + 1];
					args_found++;
				}
			}
		}
	

		//identity command
		if (strcmp(command, "name") == 0)
		{
			printf("= 0(!n)\n\n");
		}

		//version command
			else if (strcmp(command, "version") == 0)
			{
				printf("= 1.0\n\n");
			}

			else if (strcmp(command, "boardsize") == 0)
			{
				printf("= \n\n");
			}
			
			else if (strcmp(command, "clear_board") == 0)
			{
				clear_board(); //clear memory
				printf("= \n\n");
			}

			else if (strcmp(command, "showboard") == 0)
			{
				print_board();
			}

			else if (strcmp(command, "play") == 0)
			{
				//we need both bolor and coordinate
				if (arg1 == NULL || arg2 == NULL)
				{
					printf("? invalid syntax\n\n");
					continue;
				}

				int color = EMPTY;

				//check color
				if (arg1[0] == 'b' || arg1[0] == 'B') color = BLACK;
				else if (arg1[0] == 'w' || arg1[0] == 'W') color = WHITE;

				int r, c;
				//parse coord and play
				if (color != EMPTY && parse_coord(arg2, &r, &c))
				{
					if(play_move(color, r, c))
					{
						printf("= \n\n");
					}
					else
					{
						printf("? illegal move\n\n");
					}
				}
					else 
					{
						//handle simple pass check
						if (strcmp(arg2, "pass") == 0)
						{
							printf("= \n\n");
						}
						else
						{
							printf("? invalid syntax\n\n");
						}
					}
			}

			else if (strcmp(command, "genmove") == 0)
			{
				if (arg1 == NULL)
				{
					printf("? invalid syntax\n\n");
					continue;
				}

				int color = EMPTY;
				if (arg1[0] == 'b' || arg1[0] == 'B') color = BLACK;
				else if (arg1[0] == 'w' || arg1[0] == 'W') color = WHITE;

				if (color != EMPTY)
				{
					int r, c;
					
					//try to gen a move
					if (gen_move(color, &r, &c))
					{
						//convert coords back to string
						char coord_str[10];
						coord_to_str(r, c, coord_str);
						printf(" = %s\n\n", coord_str);
					}
					else
					{
						//if no move found then pass
						printf("= pass\n\n");
					}
				}
				else
				{
					printf("? invalid color\n\n");
				}
			}
		//quit command
		else if (strcmp(command, "quit") == 0)
		{
			printf("= \n\n"); //required format
			break;
		}
		
		//unknown command
		else 
		{
			printf("? unknown command\n\n");
		}
	}

	return 0;
}
				
	

