#include "cub3d.h"

void	init_player(t_player *player)
{
	player->x = 5.0;
	player->y = 5.0;
	player->dir_x = -1.0;
	player->dir_y = 0.0;
	player->plane_x = 0.0;
	player->plane_y = 0.66;
}