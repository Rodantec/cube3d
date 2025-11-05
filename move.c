/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:58:30 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:17 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 13:23:58 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 by rodantec                 ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	try_move(t_data *data, double move_x, double move_y)
{
	double	new_x;
	double	new_y;
	int		grid_x;
	int		grid_y;

	new_x = data->player.x + move_x * MOVE_SPEED;
	new_y = data->player.y + move_y * MOVE_SPEED;
	if (move_x > 0)
		grid_x = (int)(new_x + COLLISION_MARGIN);
	else
		grid_x = (int)(new_x - COLLISION_MARGIN);
	if (move_y > 0)
		grid_y = (int)(new_y + COLLISION_MARGIN);
	else
		grid_y = (int)(new_y - COLLISION_MARGIN);
	if (data->map.grid[(int)(data->player.y)][grid_x] != '1')
	{
		data->player.x = new_x;
		data->player.has_moved = 1;
	}
	if (data->map.grid[grid_y][(int)(data->player.x)] != '1')
	{
		data->player.y = new_y;
		data->player.has_moved = 1;
	}
}

static void	move_forward_backward(t_data *data)
{
	if (data->keys.w_pressed)
		try_move(data, data->player.dir_x, data->player.dir_y);
	if (data->keys.s_pressed)
		try_move(data, -data->player.dir_x, -data->player.dir_y);
}

static void	move_left_right(t_data *data)
{
	if (data->keys.a_pressed)
		try_move(data, -data->player.plane_x, -data->player.plane_y);
	if (data->keys.d_pressed)
		try_move(data, data->player.plane_x, data->player.plane_y);
}

void	move_player(t_data *data)
{
	move_forward_backward(data);
	move_left_right(data);
}

int	game_loop(t_data *data)
{
	render(data);
	return (0);
}
