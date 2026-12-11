#include "bsq.h"

int	main(int argc, char *argv[])
{
	bsq	arg;

	if (argc == 1)
	{
		init_bsq(&arg);
		int res = execute_bsq(stdin, &arg);
		if (res == -1)
		{
			free_bsq(&arg);
			return (-1);
		}
		free_bsq(&arg);
	}
	else
	{
		for (int i = 1; i < argc; i++)
		{
			FILE* file = fopen(argv[i], "r");
			if (file == NULL)
			{
				fprintf(stderr, "Error: file cannot opened.\n");
				continue;
			}

			init_bsq(&arg);
			int res = execute_bsq(file, &arg);
			if (res <= 0 && i + 1 != argc)
			{
				fprintf(stdout, "\n");
			}
			fclose(file);
			free_bsq(&arg);
		}
	}

	return (0);
}
