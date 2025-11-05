/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:59:09 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 09:59:25 by rodantec         ###   ########.fr       */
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

static int	parse_rgb(char *str, int *r, int *g, int *b)
{
	char	*comma1;
	char	*comma2;

	comma1 = ft_strchr(str, ',');
	if (!comma1)
		return (-1);
	*comma1 = '\0';
	comma2 = ft_strchr(comma1 + 1, ',');
	if (!comma2)
		return (*comma1 = ',', -1);
	*comma2 = '\0';
	*r = ft_atoi(str);
	*g = ft_atoi(comma1 + 1);
	*b = ft_atoi(comma2 + 1);
	*comma1 = ',';
	*comma2 = ',';
	if (*r < 0 || *r > 255 || *g < 0 || *g > 255 || *b < 0 || *b > 255)
		return (-1);
	return (0);
}

static int	parse_color(char *line, t_data *data, char type)
{
	int		r;
	int		g;
	int		b;
	char	*color_str;

	color_str = line + 2;
	while (*color_str == ' ')
		color_str++;
	if (parse_rgb(color_str, &r, &g, &b) == -1)
	{
		printf("Error: Invalid RGB color format\n");
		return (-1);
	}
	if (type == 'F')
		data->floor_color = (r << 16) | (g << 8) | b;
	else if (type == 'C')
		data->ceiling_color = (r << 16) | (g << 8) | b;
	return (0);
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

static char	*trim_path(char *path)
{
	char	*trimmed;
	int		len;

	while (*path == ' ')
		path++;
	len = ft_strlen(path);
	while (len > 0 && (path[len - 1] == ' ' || path[len - 1] == '\n'))
		len--;
	trimmed = malloc(len + 1);
	if (!trimmed)
		return (NULL);
	ft_strncpy(trimmed, path, len);
	trimmed[len] = '\0';
	return (trimmed);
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
	data->ceiling_color = 0x87CEEB;
	data->floor_color = 0x228B22;
	while (1)
	{
		line = get_next_line_simple(fd);
		if (!line)
			break ;
		if (ft_strncmp(line, "NO ", 3) == 0)
			data->north_path = trim_path(line + 3);
		else if (ft_strncmp(line, "SO ", 3) == 0)
			data->south_path = trim_path(line + 3);
		else if (ft_strncmp(line, "WE ", 3) == 0)
			data->west_path = trim_path(line + 3);
		else if (ft_strncmp(line, "EA ", 3) == 0)
			data->east_path = trim_path(line + 3);
		else if (ft_strncmp(line, "F ", 2) == 0)
		{
			if (parse_color(line, data, 'F') == -1)
			{
				free(line);
				close(fd);
				return (-1);
			}
			free(line);
		}
		else if (ft_strncmp(line, "C ", 2) == 0)
		{
			if (parse_color(line, data, 'C') == -1)
			{
				free(line);
				close(fd);
				return (-1);
			}
			free(line);
		}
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
