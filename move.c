/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 13:23:58 by rodantec          #+#    #+#             */
/*   Updated: 2025/10/27 15:09:48 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	try_move(t_data *data, double move_x, double move_y)
{
	double	new_x;
	double	new_y;

	new_x = data->player.x + move_x * MOVE_SPEED;
	new_y = data->player.y + move_y * MOVE_SPEED;
	if (data->map.grid[(int)new_y][(int)new_x] != '1')
	{
		data->player.x = new_x;
		data->player.y = new_y;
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

int	handle_redraw(t_data *data)
{
	mlx_clear_window(data->mlx_ptr, data->win_ptr);
	render_3d_view(data);
	mlx_put_image_to_window(data->mlx_ptr,
		data->win_ptr, data->img_ptr, 0, 0);
	return (0);
}

int	game_loop(t_data *data)
{
	move_player(data);
	rotate_player(data);
	handle_redraw(data);
	return (0);
}
