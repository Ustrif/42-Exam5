#ifndef LIFE
# define LIFE

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>

typedef struct lif
{
	int		width;
	int		height;
	int		iterations;
	int*	table;
	int*	copy;
} life;

int	run_life(life *args);

#endif