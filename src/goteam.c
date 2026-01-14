#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"

#define BUFFER_SIZE 256

int main()
{
	char buffer[BUFFER_SIZE];

	//gtp protocol expects us to listen forever
	while (fgets(buffer, BUFFER_SIZE, stdin) != NULL)
	{
		//remove newline for strcmp
		buffer[strcspn(buffer, "\n")] = 0;

		//ignore empty inputs
		if (strlen(buffer) == 0) continue;

		
		//identity command
		if (strcmp(buffer, "name") == 0)
		{
			printf("= 0(!n)\n\n");
		}

		//version command
			else if (strcmp(buffer, "version") == 0)
			{
				printf("= 1.0\n\n");
			}

			else if (strstr(buffer, "boardsize"))
			{
				printf("= \n\n");
			}
			
			else if (strstr(buffer, "clear_board"))
			{
				clear_board(); //clear memory
				printf("= \n\n");
			}

			else if (strstr(buffer, "showboard"))
			{
				print_board();
			}

		//quit command
		if (strncmp(buffer, "quit", 4) == 0)
		{
			printf("= \n\n"); //required format
			break;
		}

		//unknown command
		printf("? unknown command\n\n");
	}

	return 0;
}
