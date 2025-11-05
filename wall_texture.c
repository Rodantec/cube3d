/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:57:46 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 09:58:49 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 16:09:38 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 by rodantec                 ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_texture_img	*choose_texture(t_data *data, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x < 0)
			return (&data->textures.west);
		return (&data->textures.east);
	}
	if (ray->ray_dir_y > 0)
		return (&data->textures.south);
	return (&data->textures.north);
}

void	draw_wall_line(t_data *data, t_draw_params *p,
			t_ray *ray, t_texture_img *tex)
{
	int	y;
	int	d;
	int	tex_y;
	int	line_h;
	int	color;

	(void)ray;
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

void	calc_texture_x(t_data *data, t_texture_img *tex,
			t_ray *ray, t_draw_params *p)
{
	double	wall_x;

	if (ray->side == 0)
		wall_x = data->player.y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = data->player.x + ray->perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	p->tex_x = (int)(wall_x * (double)tex->width);
	if ((ray->side == 0 && ray->ray_dir_x < 0)
		|| (ray->side == 1 && ray->ray_dir_y > 0))
		p->tex_x = tex->width - p->tex_x - 1;
}

void	draw_wall(t_data *data, t_draw_params *p, t_ray *ray)
{
	t_texture_img	*tex;

	tex = choose_texture(data, ray);
	calc_texture_x(data, tex, ray, p);
	draw_wall_line(data, p, ray, tex);
}
