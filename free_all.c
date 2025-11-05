/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:30:00 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:19 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_textures(t_data *data)
{
	if (data->textures.north.img)
		mlx_destroy_image(data->mlx_ptr, data->textures.north.img);
	if (data->textures.south.img)
		mlx_destroy_image(data->mlx_ptr, data->textures.south.img);
	if (data->textures.west.img)
		mlx_destroy_image(data->mlx_ptr, data->textures.west.img);
	if (data->textures.east.img)
		mlx_destroy_image(data->mlx_ptr, data->textures.east.img);
}

void	free_map(t_map *map)
{
	int	i;

	if (map->grid)
	{
		i = 0;
		while (i < map->height)
		{
			if (map->grid[i])
				free(map->grid[i]);
			i++;
		}
		free(map->grid);
		map->grid = NULL;
	}
	map->width = 0;
	map->height = 0;
}

void	free_all(t_data *data)
{
	free_texture_pixels(data);
	free_textures(data);
	free_map(&data->map);
	if (data->mlx_ptr && data->win_ptr)
		mlx_destroy_window(data->mlx_ptr, data->win_ptr);
	if (data->mlx_ptr)
	{
		mlx_destroy_display(data->mlx_ptr);
		free(data->mlx_ptr);
	}
}
