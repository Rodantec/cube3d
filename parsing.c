/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 12:00:00 by rodantec          #+#    #+#             */
/*   Updated: 2025/10/28 12:16:29 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

static char	*get_next_line_simple(int fd)
{
	char	buffer[1024];
	char	*line;
	int		i;
	ssize_t	ret;

	i = 0;
	while (i < 1023)
	{
		ret = read(fd, &buffer[i], 1);
		if (ret <= 0)
			break ;
		if (buffer[i] == '\n')
			break ;
		i++;
	}
	if (ret <= 0 && i == 0)
		return (NULL);
	buffer[i] = '\0';
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (buffer[i])
	{
		line[i] = buffer[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static int	append_line(char ***grid, int *height, char *line)
{
	char	**new_grid;
	int		i;

	new_grid = malloc(sizeof(char *) * (*height + 2));
	if (!new_grid)
		return (-1);
	i = 0;
	while (i < *height)
	{
		new_grid[i] = (*grid)[i];
		i++;
	}
	new_grid[i] = line;
	new_grid[i + 1] = NULL;
	if (*grid)
		free(*grid);
	*grid = new_grid;
	(*height)++;
	return (0);
}

int	load_map(const char *filename, t_data *data)
{
	int		fd;
	char	*line;
	int		len;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (-1);
	data->map.grid = NULL;
	data->map.height = 0;
	data->map.width = 0;
	while (1)
	{
		line = get_next_line_simple(fd);
		if (!line)
			break ;
		if (ft_strncmp(line, "NO ", 3) == 0)
			data->north_path = ft_strdup(line + 3);
		else if (ft_strncmp(line, "SO ", 3) == 0)
			data->south_path = ft_strdup(line + 3);
		else if (ft_strncmp(line, "WE ", 3) == 0)
			data->west_path = ft_strdup(line + 3);
		else if (ft_strncmp(line, "EA ", 3) == 0)
			data->east_path = ft_strdup(line + 3);
		else if (line[0] == '\0')
			free(line);
		else
		{
			if (append_line(&data->map.grid, &data->map.height, line) == -1)
			{
				close(fd);
				return (-1);
			}
			len = (int)ft_strlen(line);
			if (len > data->map.width)
				data->map.width = len;
		}
	}
	close(fd);
	if (data->map.height == 0)
		return (-1);
	return (0);
}
