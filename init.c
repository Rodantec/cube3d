/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:59:43 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 10:00:11 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_player_direction_north_south(t_player *player, char dir)
{
	if (dir == 'N')
	{
		player->dir_x = 0.0;
		player->dir_y = -1.0;
		player->plane_x = 0.66;
		player->plane_y = 0.0;
	}
	else if (dir == 'S')
	{
		player->dir_x = 0.0;
		player->dir_y = 1.0;
		player->plane_x = -0.66;
		player->plane_y = 0.0;
	}
}

static void	set_player_direction_east_west(t_player *player, char dir)
{
	if (dir == 'E')
	{
		player->dir_x = 1.0;
		player->dir_y = 0.0;
		player->plane_x = 0.0;
		player->plane_y = 0.66;
	}
	else if (dir == 'W')
	{
		player->dir_x = -1.0;
		player->dir_y = 0.0;
		player->plane_x = 0.0;
		player->plane_y = -0.66;
	}
}

static int	find_player_in_map(t_data *data, t_player *player)
{
	int	y;
	int	x;

	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < (int)ft_strlen(data->map.grid[y]))
		{
			if (data->map.grid[y][x] == 'N' || data->map.grid[y][x] == 'S'
				|| data->map.grid[y][x] == 'E' || data->map.grid[y][x] == 'W')
			{
				player->x = x + 0.5;
				player->y = y + 0.5;
				if (data->map.grid[y][x] == 'N' || data->map.grid[y][x] == 'S')
					set_player_direction_north_south(player, data->map.grid[y][x]);
				else
					set_player_direction_east_west(player, data->map.grid[y][x]);
				data->map.grid[y][x] = '0';
				return (1);
			}
			x++;
		}
		y++;
	}
	return (0);
}

int	init_player(t_data *data)
{
	if (!find_player_in_map(data, &data->player))
	{
		printf("Error: No player position found in map (N, S, E, or W)\n");
		return (1);
	}
	return (0);
}
