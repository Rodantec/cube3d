#include "cub3d.h"

void	free_textures(t_data *data)
{
	if (data->textures.north_img)
		mlx_destroy_image(data->mlx_ptr, data->textures.north_img);
	if (data->textures.south_img)
		mlx_destroy_image(data->mlx_ptr, data->textures.south_img);
	if (data->textures.west_img)
		mlx_destroy_image(data->mlx_ptr, data->textures.west_img);
	if (data->textures.east_img)
		mlx_destroy_image(data->mlx_ptr, data->textures.east_img);
	if (data->textures.door_img)
		mlx_destroy_image(data->mlx_ptr, data->textures.door_img);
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