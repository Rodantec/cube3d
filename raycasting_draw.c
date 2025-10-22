/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_draw.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:33:50 by rodantec          #+#    #+#             */
/*   Updated: 2025/10/22 12:37:36 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_ceil_and_floor(t_data *data, int x, t_draw_params *params)
{
	int	y;

	y = 0;
	while (y < params->draw_start)
	{
		put_pixel_to_image(data, x, y, 0x87CEEB);
		y++;
	}
	y = params->draw_end + 1;
	while (y < WINDOW_HEIGHT)
	{
		put_pixel_to_image(data, x, y, 0x228B22);
		y++;
	}
}

static void	draw_wall(t_data *data, t_draw_params *params)
{
	int	y;

	y = params->draw_start;
	while (y <= params->draw_end)
	{
		put_pixel_to_image(data, params->x, y, params->color);
		y++;
	}
}

static void	calc_draw_params(t_ray *ray, t_draw_params *params)
{
	int	line_height;

	if (ray->perp_wall_dist < 0.1)
		ray->perp_wall_dist = 0.1;
	line_height = (int)(WINDOW_HEIGHT / ray->perp_wall_dist);
	params->draw_start = -line_height / 2 + WINDOW_HEIGHT / 2;
	if (params->draw_start < 0)
		params->draw_start = 0;
	params->draw_end = line_height / 2 + WINDOW_HEIGHT / 2;
	if (params->draw_end >= WINDOW_HEIGHT)
		params->draw_end = WINDOW_HEIGHT - 1;
	if (params->draw_end < params->draw_start)
		params->draw_end = params->draw_start;
	if (ray->side == 1)
		params->color = 0x999999 / 2;
	else
		params->color = 0xCCCCCC;
}

void	draw_vertical_line(t_data *data, int x, t_ray *ray)
{
	t_draw_params	params;

	params.x = x;
	calc_draw_params(ray, &params);
	draw_ceil_and_floor(data, x, &params);
	draw_wall(data, &params);
}

void	render_3d_view(t_data *data)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WINDOW_WIDTH)
	{
		init_ray(&ray, data, x);
		calc_step_and_side_dist(&ray, data);
		perform_dda(&ray, data);
		calc_perp_wall_dist(&ray, data);
		draw_vertical_line(data, x, &ray);
		x++;
	}
	mlx_put_image_to_window(data->mlx_ptr, data->win_ptr,
		data->img_ptr, 0, 0);
}
