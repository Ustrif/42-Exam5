#include "life.h"

static int fill_table(life* args)
{
	char 	c = 0;
	int		x = 0;
	int		y = 0;
	int		draw = 0;

	while (read(0, &c, 1) > 0)
	{
		if (c == '\n')
		{
			continue;
		}
		else if (c == 'w')
		{
			if (x > 0)
			{
				x--;
				if (draw)
				{
					args->table[x * args->width + y] = 1;
				}
			}
		}
		else if (c == 'a')
		{
			if (y > 0)
			{
				y--;
				if (draw)
				{
					args->table[x * args->width + y] = 1;
				}
			}
		}
		else if (c == 's')
		{
			if (x < args->height - 1)
			{
				x++;
				if (draw)
				{
					args->table[x * args->width + y] = 1;
				}
			}
		}
		else if (c == 'd')
		{
			if (y < args->width - 1)
			{
				y++;
				if (draw)
				{
					args->table[x * args->width + y] = 1;
				}
			}
		}
		else if (c == 'x')
		{
			if (draw)
				draw = 0;
			else
			{
				draw = 1;
				args->table[x * args->width + y] = 1;
			}
		}
		else
		{
			return (-1);
		}
	}
	return (0);
}

static void print_table(life* args)
{
	size_t size = args->height * args->width;

	for (size_t i = 0; i < size; i++)
	{
		if (args->table[i] == 1)
			putchar('O');
		else
			putchar(' '); // NORMALDE BOŞLUK OLACAK.
		if ((i + 1) % args->width == 0)
		{
			putchar('\n');
		}
	}
}

static void run(life* args)
{
	for (int i = 0; i < args->iterations; i++)
	{
		for (int x = 0; x < args->height; x++)
		{
			for (int y = 0; y < args->width; y++)
			{
				int	life = 0;

				int	left = y - 1;
				int	right = y + 1;
				int up = x - 1;
				int	down = x + 1;

				if (left >= 0)
				{
					if (up >= 0)
					{
						int	index = up * args->width + left;
						if (args->table[index] == 1)
							life++;
					}
					{
						int	index = x * args->width + left;
						if (args->table[index] == 1)
							life++;
					}
					if (down < args->height)
					{
						int	index = down * args->width + left;
						if (args->table[index] == 1)
							life++;
					}
				}
				if (right < args->width)
				{
					if (up >= 0)
					{
						int	index = up * args->width + right;
						if (args->table[index] == 1)
							life++;
					}
					{
						int	index = x * args->width + right;
						if (args->table[index] == 1)
							life++;
					}
					if (down < args->height)
					{
						int	index = down * args->width + right;
						if (args->table[index] == 1)
							life++;
					}
				}
				if (up >= 0)
				{
					int index = up * args->width + y;
					if (args->table[index] == 1)
						life++;
				}
				if (down < args->height)
				{
					int index = down * args->width + y;
					if (args->table[index] == 1)
						life++;
				}

				if (args->table[x * args->width + y] == 1 && life >= 2 && life <= 3)
					args->copy[x * args->width + y] = 1;
				else
					args->copy[x * args->width + y] = 0;
				
				if (args->table[x * args->width + y] == 0 && life == 3)
					args->copy[x * args->width + y] = 1;
			}
		}
		int* temp = args->table;
		args->table = args->copy;
		args->copy = temp;
	}
}

int	run_life(life* args)
{
	//printf("%d, %d, %d\n", args->width, args->height, args->iterations);

	if (fill_table(args) == -1)
	{
		return (-1);
	}
	run(args);
	print_table(args);
	return (0);
}
