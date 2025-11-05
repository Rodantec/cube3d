/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:59:55 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:18 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "libft/libft.h"

int	init_mlx(t_data *data)
{
	data->mlx_ptr = mlx_init();
	if (!data->mlx_ptr)
		return (printf("Error initializing MiniLibX\n"), 1);
	data->win_ptr = mlx_new_window(data->mlx_ptr, WINDOW_WIDTH,
			WINDOW_HEIGHT, "cub3d");
	if (!data->win_ptr)
	{
		printf("Error: mlx_new_window() failed.\n");
		free_all(data);
		return (1);
	}
	data->img_ptr = mlx_new_image(data->mlx_ptr, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!data->img_ptr)
	{
		printf("Error: mlx_new_image() failed.\n");
		mlx_destroy_window(data->mlx_ptr, data->win_ptr);
		mlx_destroy_display(data->mlx_ptr);
		free(data->mlx_ptr);
		return (1);
	}
	data->img_data = mlx_get_data_addr(data->img_ptr,
			&data->bits_per_pixel, &data->line_length, &data->endian);
	if (!data->img_data)
		return (printf("Error: mlx_get_data_addr() failed.\n"), 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
	{
		printf("Usage: %s <map_file>\n", argv[0]);
		return (1);
	}
	ft_memset(&data, 0, sizeof(t_data));
	if (init_mlx(&data))
		return (1);
	if (load_map(argv[1], &data) == -1)
		return (printf("Error: failed to load map\n"), 1);
	if (init_player(&data))
		return (printf("Error: failed to initialize player\n"), 1);
	if (init_textures(&data))
	{
		printf("Error: failed to load textures\n");
		return (free_all(&data), 1);
	}
	data.texture_pixels = NULL;
	render_images(&data);
	mlx_loop_hook(data.mlx_ptr, game_loop, &data);
	mlx_hook(data.win_ptr, 2, 1L << 0, handle_key_press, &data);
	mlx_hook(data.win_ptr, 3, 1L << 1, handle_key_release, &data);
	mlx_hook(data.win_ptr, 17, 0, handle_close, &data);
	mlx_loop(data.mlx_ptr);
	return (0);
}
