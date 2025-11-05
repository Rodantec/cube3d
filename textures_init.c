/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_init.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 13:33:12 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:18 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdio.h>

static int	load_texture(t_data *data, t_texture_img *tex, char *path)
{
	tex->img = mlx_xpm_file_to_image(data->mlx_ptr, path,
			&tex->width, &tex->height);
	if (!tex->img)
	{
		printf("Error: failed to load texture: %s\n", path);
		return (1);
	}
	tex->addr = (int *)mlx_get_data_addr(tex->img, &tex->bits_per_pixel,
			&tex->line_length, &tex->endian);
	if (!tex->addr)
	{
		printf("Error: failed to get texture data: %s\n", path);
		return (1);
	}
	return (0);
}

int	init_textures(t_data *data)
{
	if (load_texture(data, &data->textures.north, data->north_path))
		return (1);
	if (load_texture(data, &data->textures.south, data->south_path))
		return (1);
	if (load_texture(data, &data->textures.west, data->west_path))
		return (1);
	if (load_texture(data, &data->textures.east, data->east_path))
		return (1);
	return (0);
}
