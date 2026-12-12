#include "life.h"

static int init_args(life* args, char *argv[])
{
	args->width = atoi(argv[1]);
	args->height = atoi(argv[2]);
	args->iterations = atoi(argv[3]);
	args->table = NULL;
	args->copy = NULL;

	if (args->width <= 0)
	{
		return (-1);
	}
	else if (args->height <= 0)
	{
		return (-1);
	}
	else if (args->iterations < 0)
	{
		return (-1);
	}
	return (0);
}

static int init_table(life* args)
{
	size_t size = args->height * args->width;
	args->table = (int *) malloc(size * sizeof(int));
	if (!args->table)
	{
		return (-1);
	}
	args->copy = (int *) malloc(size * sizeof(int));
	if (!args->copy)
	{
		return (-1);
	}
	for (size_t i = 0; i < size; i++)
	{
		args->table[i] = 0;
		args->copy[i] = 0;
	}
	return (1);
}

static void free_args(life* args)
{
	if (args->table)
		free(args->table);
	if (args->copy)
		free(args->copy);
}

int	main(int argc, char *argv[])
{
	life args;
	if (argc == 4)
	{
		int res = init_args(&args, argv);
		if (res == -1)
		{
			return (1);
		}
		res = init_table(&args);
		if (res == -1)
		{
			free_args(&args);
			return (1);
		}
		res = run_life(&args);
		if (res == -1)
		{
			free_args(&args);
			return (1);
		}
		free_args(&args);
	}
	else
	{
		return (1);
	}
	return (0);
}
