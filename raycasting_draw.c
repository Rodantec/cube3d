/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_draw.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:58:55 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:15 by rodantec         ###   ########.fr       */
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
	int	pixel;

	if (x < 0 || x >= tex->width || y < 0 || y >= tex->height)
		return (0);
	pixel = y * (tex->line_length / 4) + x;
	return (tex->addr[pixel]);
}

static void	calc_draw_params(t_ray *ray, t_draw_params *p, t_data *data)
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
	if (ray->side == 0)
		ray->wall_x = data->player.y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		ray->wall_x = data->player.x + ray->perp_wall_dist * ray->ray_dir_x;
	ray->wall_x -= floor(ray->wall_x);
}

void	draw_vertical_line(t_data *data, int x, t_ray *ray)
{
	t_draw_params	p;

	p.x = x;
	calc_draw_params(ray, &p, data);
	draw_ceil_and_floor(data, x, &p);
	draw_wall(data, &p, ray);
}

static void	update_texture_pixels(t_data *data, int **texture_pixels,
								t_ray *ray, int x)
{
	t_texture_img	*tex;
	int				tex_x;
	int				tex_y;
	int				y;
	int				color;
	double			step;
	double			tex_pos;

	tex = choose_texture(data, ray);
	tex_x = (int)(ray->wall_x * tex->width);
	if ((ray->side == 0 && ray->ray_dir_x < 0)
		|| (ray->side == 1 && ray->ray_dir_y > 0))
		tex_x = tex->width - tex_x - 1;
	step = 1.0 * tex->height / ray->line_height;
	tex_pos = (ray->draw_start - WINDOW_HEIGHT / 2 + ray->line_height / 2) * step;
	y = ray->draw_start;
	while (y < ray->draw_end)
	{
		tex_y = (int)tex_pos & (tex->height - 1);
		tex_pos += step;
		color = get_texture_color(tex, tex_x, tex_y);
		if (ray->side == 1)
			color = (color >> 1) & 8355711;
		if (color > 0)
			texture_pixels[y][x] = color;
		y++;
	}
}

void	render_3d_view_to_buffer(t_data *data, int **texture_pixels)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WINDOW_WIDTH)
	{
		init_ray(&ray);
		ray.camera_x = 2 * x / (double)WINDOW_WIDTH - 1;
		ray.ray_dir_x = data->player.dir_x + data->player.plane_x * ray.camera_x;
		ray.ray_dir_y = data->player.dir_y + data->player.plane_y * ray.camera_x;
		ray.map_x = (int)data->player.x;
		ray.map_y = (int)data->player.y;
		ray.delta_dist_x = fabs(1 / ray.ray_dir_x);
		ray.delta_dist_y = fabs(1 / ray.ray_dir_y);
		calc_step_and_side_dist(&ray, data);
		perform_dda(&ray, data);
		calc_perp_wall_dist(&ray, data);
		if (ray.perp_wall_dist < 0.1)
			ray.perp_wall_dist = 0.1;
		ray.line_height = (int)(WINDOW_HEIGHT / ray.perp_wall_dist);
		ray.draw_start = -ray.line_height / 2 + WINDOW_HEIGHT / 2;
		if (ray.draw_start < 0)
			ray.draw_start = 0;
		ray.draw_end = ray.line_height / 2 + WINDOW_HEIGHT / 2;
		if (ray.draw_end >= WINDOW_HEIGHT)
			ray.draw_end = WINDOW_HEIGHT - 1;
		if (ray.side == 0)
			ray.wall_x = data->player.y + ray.perp_wall_dist * ray.ray_dir_y;
		else
			ray.wall_x = data->player.x + ray.perp_wall_dist * ray.ray_dir_x;
		ray.wall_x -= floor(ray.wall_x);
		update_texture_pixels(data, texture_pixels, &ray, x);
		x++;
	}
}

void	render_3d_view(t_data *data)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WINDOW_WIDTH)
	{
		init_ray(&ray);
		ray.camera_x = 2 * x / (double)WINDOW_WIDTH - 1;
		ray.ray_dir_x = data->player.dir_x + data->player.plane_x * ray.camera_x;
		ray.ray_dir_y = data->player.dir_y + data->player.plane_y * ray.camera_x;
		ray.map_x = (int)data->player.x;
		ray.map_y = (int)data->player.y;
		ray.delta_dist_x = fabs(1 / ray.ray_dir_x);
		ray.delta_dist_y = fabs(1 / ray.ray_dir_y);
		calc_step_and_side_dist(&ray, data);
		perform_dda(&ray, data);
		calc_perp_wall_dist(&ray, data);
		draw_vertical_line(data, x, &ray);
		x++;
	}
	mlx_put_image_to_window(data->mlx_ptr,
		data->win_ptr, data->img_ptr, 0, 0);
}
