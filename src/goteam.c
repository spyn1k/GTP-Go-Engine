#include <stdio.h>
#include <stdlib.h>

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

		if (strncmp(buffer, "quit", 4) == 0)
		{
			printf("= \n\n"); //required format
			break;
		}

		//tell ref unknown command
		printf("? unknown command\n\n");
	}

	return 0;
}
