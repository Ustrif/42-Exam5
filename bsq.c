#include "bsq.h"

static int init_args(FILE* file, bsq* bs)
{
	char	nl = ' ';
	int	res = fscanf(file, "%d%c%c%c%c", &bs->height, &bs->blank, &bs->wall, &bs->fill, &nl);
	if (res == -1)
	{
		fprintf(stderr, "Error: First line error.\n");
		return (-1);
	}
	if (nl != '\n')
	{
		fprintf(stderr, "Error: every line must contain nl\n");
		return (-1);
	}
	if (bs->blank == bs->wall || bs->blank == bs->fill || bs->wall == bs->fill)
	{
		fprintf(stderr, "Error: same char in args\n");
		return (-1);
	}
	//printf("%d %c %c %c--\n", bs->height, bs->blank, bs->wall, bs->fill);
	return (0);
}

static int take_map(FILE* file, bsq* bs)
{
	char* 	line = NULL;
	size_t	len = 0;

	ssize_t res = getline(&line, &len, file);
	if (res == -1)
	{
		fprintf(stderr, "Error: file first read\n");
		free(line);
		return (-1);
	}
	if (line[res - 1] != '\n')
	{
		fprintf(stderr, "Error: second line not contain nl\n");
		free(line);
		return (-1);
	}
	bs->len = res - 1;
	bs->map = (int*) malloc(bs->height * bs->len * sizeof(int));
	if (!bs->map)
	{
		free(line);
		fprintf(stderr, "Error: malloc error\n");
		return (-1);
	}
	for (int i = 0; i < bs->len; i++)
	{
		if (line[i] == bs->wall)
			bs->map[i] = 0;
		else if (line[i] == bs->blank)
			bs->map[i] = 1;
		else
		{
			fprintf(stderr, "Error: unknown char in second line\n");
			free(line);
			return (-1);
		}
	}
	free(line);

	// DONGU BURADA OLMALI!
	for (int i = 0; i < bs->height - 1; i++)
	{
		line = NULL;
		len = 0;

		ssize_t res = getline(&line, &len, file);
		if (res == -1)
		{
			fprintf(stderr, "Error: file %d read\n", i);
			free(line);
			return (-1);
		}
		if (line[res - 1] != '\n')
		{
			fprintf(stderr, "Error: %d line not contain nl\n", i);
			free(line);
			return (-1);
		}
		if (res - 1 != bs->len)
		{
			fprintf(stderr, "Error: %d line different len\n", i);
			free(line);
			return (-1);
		}
		for (int j = 0; j < bs->len; j++)
		{
			int index = (i + 1) * bs->len + j;
			if (line[j] == bs->wall)
				bs->map[index] = 0;
			else if (line[j] == bs->blank)
				bs->map[index] = 1;
			else
			{
				fprintf(stderr, "Error: unknown char in %d line\n", i);
				free(line);
				return (-1);
			}
		}
		free(line);
	}

	line = NULL;
	len = 0;
	res = getline(&line, &len, file);
	if (res != -1)
	{
		fprintf(stderr, "Error: extra lines\n");
		free(line);
		return (-1);
	}
	if (res == -1)
	{
		free(line);
	}
	return (0);
}

static void	execute_alg(bsq* bs)
{
	for (int i = 0; i < bs->height; i++)
	{
		for (int y = 0; y < bs->len; y++)
		{
			int	index = (i * bs->len) + y;

			if (i == 0 && bs->map[index] != 0)
			{
				if (bs->best_edge < 1)
				{
					bs->best_edge = 1;
					bs->best_x = i;
					bs->best_y = y;
				}
			}
			else if (y == 0 && bs->map[index] != 0)
			{
				if (bs->best_edge < 1)
				{
					bs->best_edge = 1;
					bs->best_x = i;
					bs->best_y = y;
				}
			}
			else if (bs->map[index] == 0)
			{}
			else 
			{
				int	l = bs->map[index - 1];
				int up = bs->map[index - bs->len];
				int lup = bs->map[index - bs->len - 1];

				int min = l;
				if (min > up)
					min = up;
				if (min > lup)
					min = lup;
				
				int next_val = min + 1;
				bs->map[index] = next_val;
				
				if (bs->best_edge < next_val)
				{
					bs->best_x = i;
					bs->best_y = y;
					bs->best_edge = next_val;
				}
			}
		}
	}
	//printf("best-x:%d, best-y:%d, best-edge:%d \n", bs->best_x, bs->best_y, bs->best_edge);
}

static void fix_map(bsq* bs)
{
	for (int i = bs->best_x; bs->best_x - i != bs->best_edge; i--)
	{
		for (int y = bs->best_y; bs->best_y - y != bs->best_edge; y--)
		{
			int	index = (i * bs->len) + y;

			bs->map[index] = -1;
		}
	}
}

static void print_res(bsq* bs)
{
	int	size = bs->len * bs->height;

	for (int i = 0; i < size; i++)
	{
		int	data = bs->map[i];
		if (data == 0)
		{
			fprintf(stdout, "%c", bs->wall);
		}
		else if (data == -1)
		{
			fprintf(stdout, "%c", bs->fill);
		}
		else
		{
			fprintf(stdout, "%c", bs->blank);
		}
		if ((i + 1)% bs->len == 0)
			fprintf(stdout, "\n");
	}
}

/*
static void	print_map(bsq* bs)
{
	int	size = bs->len * bs->height;

	for (int i = 0; i < size; i++)
	{
		fprintf(stdout, "%d", bs->map[i]);
		if ((i + 1)% bs->len == 0)
			fprintf(stdout, "\n");
	}
}
*/

int	execute_bsq(FILE* file, bsq* bs)
{
	int res = init_args(file, bs);
	if (res == -1)
	{
		return (-1);
	}
	res = take_map(file, bs);
	if (res == -1)
	{
		return (-1);
	}
	//print_map(bs); printf("BSQ\n"); // kaldir.
	execute_alg(bs);
	//print_map(bs); printf("BSQ\n"); // kaldir.
	fix_map(bs);
	//print_map(bs); printf("BSQ\n"); // kaldir.
	print_res(bs);
	return (0);
}
