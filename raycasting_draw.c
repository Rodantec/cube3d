/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_draw.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:33:50 by rodantec          #+#    #+#             */
/*   Updated: 2025/10/23 13:36:17 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_ceil_and_floor(t_data *data, int x, t_draw_params *p)
{
	int	y;

	y = 0;
	while (y < p->draw_start)
		put_pixel_to_image(data, x, y++, 0x87CEEB);
	y = p->draw_end + 1;
	while (y < WINDOW_HEIGHT)
		put_pixel_to_image(data, x, y++, 0x228B22);
}

static int	get_texture_color(t_texture_img *tex, int x, int y)
{
	char	*pixel;

	pixel = tex->addr + y * tex->line_length + x * (tex->bits_per_pixel / 8);
	return (*(unsigned int *)pixel);
}

static t_texture_img	*choose_texture(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			return (&data->textures.west);
		return (&data->textures.east);
	}
	if (ray->ray_dir_y > 0)
		return (&data->textures.north);
	return (&data->textures.south);
}

static void	draw_wall_line(t_data *data, t_draw_params *p,
			t_ray *ray, t_texture_img *tex)
{
	(void)ray;
	int		y;
	int		d;
	int		tex_y;
	int		line_h;
	int		color;

	y = p->draw_start;
	line_h = p->draw_end - p->draw_start + 1;
	while (y <= p->draw_end)
	{
		d = y * 256 - WINDOW_HEIGHT * 128 + line_h * 128;
		tex_y = ((d * tex->height) / line_h) / 256;
		if (tex_y < 0)
			tex_y = 0;
		else if (tex_y >= tex->height)
			tex_y = tex->height - 1;
		color = get_texture_color(tex, p->tex_x, tex_y);
		put_pixel_to_image(data, p->x, y, color);
		y++;
	}
}

static void	calc_texture_x(t_data *data, t_texture_img *tex, t_ray *ray, t_draw_params *p)
{
	double	wall_x;

	if (ray->side == 0)
		wall_x = data->player.y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = data->player.x + ray->perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	p->tex_x = (int)(wall_x * (double)tex->width);
	if ((ray->side == 0 && ray->ray_dir_x > 0)
		|| (ray->side == 1 && ray->ray_dir_y < 0))
		p->tex_x = tex->width - p->tex_x - 1;
}

static void	draw_wall(t_data *data, t_draw_params *p, t_ray *ray)
{
	t_texture_img	*tex;

	tex = choose_texture(data, ray);
	calc_texture_x(data, tex, ray, p);
	draw_wall_line(data, p, ray, tex);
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
	mlx_put_image_to_window(data->mlx_ptr, data->win_ptr,
		data->img_ptr, 0, 0);
}
