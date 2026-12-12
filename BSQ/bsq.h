#ifndef BSQ
# define BSQ

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>

typedef struct bs
{
	char	fill;
	char	blank;
	char	wall;
	int		height;
	int		len;
	int*	map;
	int		best_x;
	int		best_y;
	int		best_edge;
} bsq;

void	init_bsq(bsq* bs);
void	free_bsq(bsq* bs);
int		execute_bsq(FILE* file, bsq* bs);

#endif