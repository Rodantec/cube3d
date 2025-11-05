/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_draw.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:58:55 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 09:59:00 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_draw.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:33:50 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 by rodantec                 ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_ceil_and_floor(t_data *data, int x, t_draw_params *p)
{
	int	y;

	y = 0;
	while (y < p->draw_start)
		put_pixel_to_image(data, x, y++, data->ceiling_color);
	y = p->draw_end + 1;
	while (y < WINDOW_HEIGHT)
		put_pixel_to_image(data, x, y++, data->floor_color);
}

int	get_texture_color(t_texture_img *tex, int x, int y)
{
	char	*pixel;

	if (x < 0 || x >= tex->width || y < 0 || y >= tex->height)
		return (0);
	pixel = tex->addr + y * tex->line_length + x * (tex->bits_per_pixel / 8);
	return (*(unsigned int *)pixel);
}

static void	calc_draw_params(t_ray *ray, t_draw_params *p)
{
	int	line_h;

	if (ray->perp_wall_dist < 0.1)
		ray->perp_wall_dist = 0.1;
	line_h = (int)(WINDOW_HEIGHT / ray->perp_wall_dist);
	p->draw_start = -line_h / 2 + WINDOW_HEIGHT / 2;
	if (p->draw_start < 0)
		p->draw_start = 0;
	p->draw_end = line_h / 2 + WINDOW_HEIGHT / 2;
	if (p->draw_end >= WINDOW_HEIGHT)
		p->draw_end = WINDOW_HEIGHT - 1;
	if (p->draw_end < p->draw_start)
		p->draw_end = p->draw_start;
}

void	draw_vertical_line(t_data *data, int x, t_ray *ray)
{
	t_draw_params	p;

	p.x = x;
	calc_draw_params(ray, &p);
	draw_ceil_and_floor(data, x, &p);
	draw_wall(data, &p, ray);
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
	mlx_put_image_to_window(data->mlx_ptr,
		data->win_ptr, data->img_ptr, 0, 0);
}
