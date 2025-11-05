/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_buffer.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:30:00 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:18 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_texture_pixels(t_data *data)
{
	int	i;

	if (data->texture_pixels)
		free_texture_pixels(data);
	data->texture_pixels = ft_calloc(WINDOW_HEIGHT + 1,
			sizeof(int *));
	if (!data->texture_pixels)
		return ;
	i = 0;
	while (i < WINDOW_HEIGHT)
	{
		data->texture_pixels[i] = ft_calloc(WINDOW_WIDTH + 1,
				sizeof(int));
		if (!data->texture_pixels[i])
		{
			while (--i >= 0)
				free(data->texture_pixels[i]);
			free(data->texture_pixels);
			data->texture_pixels = NULL;
			return ;
		}
		i++;
	}
}

void	free_texture_pixels(t_data *data)
{
	int	i;

	if (!data->texture_pixels)
		return ;
	i = 0;
	while (i < WINDOW_HEIGHT)
	{
		if (data->texture_pixels[i])
			free(data->texture_pixels[i]);
		i++;
	}
	free(data->texture_pixels);
	data->texture_pixels = NULL;
}
