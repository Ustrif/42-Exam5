#include "bsq.h"

void	init_bsq(bsq* bs)
{
	bs->fill = 'x';
	bs->blank = '.';
	bs->wall = 'o';
	bs->height = 0;
	bs->len = 0;
	bs->best_x = 0;
	bs->best_y = 0;
	bs->best_edge = 0;
	bs->map = NULL;
}

void	free_bsq(bsq* bs)
{
	if (bs->map)
		free(bs->map);
}
