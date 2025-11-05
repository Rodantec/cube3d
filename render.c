/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:30:00 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:18 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	set_frame_image_pixel(t_data *data, int x, int y)
{
	char			*dst;
	unsigned int	color;

	if (data->texture_pixels[y][x] > 0)
		color = data->texture_pixels[y][x];
	else if (y < WINDOW_HEIGHT / 2)
		color = data->ceiling_color;
	else
		color = data->floor_color;
	dst = data->img_data + (y * data->line_length
			+ x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

static void	render_frame(t_data *data)
{
	int		x;
	int		y;

	y = 0;
	while (y < WINDOW_HEIGHT)
	{
		x = 0;
		while (x < WINDOW_WIDTH)
		{
			set_frame_image_pixel(data, x, y);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(data->mlx_ptr, data->win_ptr,
		data->img_ptr, 0, 0);
}

static void	update_texture_pixels(t_data *data, t_ray *ray, int x)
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
	tex_pos = (ray->draw_start - WINDOW_HEIGHT / 2
			+ ray->line_height / 2) * step;
	y = ray->draw_start;
	while (y < ray->draw_end)
	{
		tex_y = (int)tex_pos & (tex->height - 1);
		tex_pos += step;
		color = get_texture_color(tex, tex_x, tex_y);
		if (ray->side == 1)
			color = (color >> 1) & 8355711;
		if (color > 0)
			data->texture_pixels[y][x] = color;
		y++;
	}
}

static void	cast_rays(t_data *data)
{
	t_ray	*ray;
	int		x;

	ray = &data->ray;
	x = 0;
	while (x < WINDOW_WIDTH)
	{
		init_ray(ray);
		ray->camera_x = 2 * x / (double)WINDOW_WIDTH - 1;
		ray->ray_dir_x = data->player.dir_x
			+ data->player.plane_x * ray->camera_x;
		ray->ray_dir_y = data->player.dir_y
			+ data->player.plane_y * ray->camera_x;
		ray->map_x = (int)data->player.x;
		ray->map_y = (int)data->player.y;
		ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
		ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
		calc_step_and_side_dist(ray, data);
		perform_dda(ray, data);
		calc_perp_wall_dist(ray, data);
		if (ray->perp_wall_dist < 0.1)
			ray->perp_wall_dist = 0.1;
		ray->line_height = (int)(WINDOW_HEIGHT / ray->perp_wall_dist);
		ray->draw_start = -ray->line_height / 2 + WINDOW_HEIGHT / 2;
		if (ray->draw_start < 0)
			ray->draw_start = 0;
		ray->draw_end = ray->line_height / 2 + WINDOW_HEIGHT / 2;
		if (ray->draw_end >= WINDOW_HEIGHT)
			ray->draw_end = WINDOW_HEIGHT - 1;
		if (ray->side == 0)
			ray->wall_x = data->player.y
				+ ray->perp_wall_dist * ray->ray_dir_y;
		else
			ray->wall_x = data->player.x
				+ ray->perp_wall_dist * ray->ray_dir_x;
		ray->wall_x -= floor(ray->wall_x);
		update_texture_pixels(data, ray, x);
		x++;
	}
}

void	render_images(t_data *data)
{
	init_texture_pixels(data);
	if (!data->texture_pixels)
		return ;
	cast_rays(data);
	render_frame(data);
}

int	render(t_data *data)
{
	data->player.has_moved = 0;
	move_player(data);
	rotate_player(data);
	if (data->player.has_moved == 0)
		return (0);
	render_images(data);
	return (0);
}
