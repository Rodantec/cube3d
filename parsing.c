#include "cub3d.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

static char	*get_next_line_simple(int fd)
{
	char	buffer[1024];
	char	*line = NULL;
	int		i = 0;
	ssize_t	ret;

	while ((ret = read(fd, &buffer[i], 1)) > 0)
	{
		if (buffer[i] == '\n')
			break ;
		i++;
		if (i >= 1023)
			break ;
	}
	if (ret <= 0 && i == 0)
		return (NULL);
	buffer[i] = '\0';
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	for (int j = 0; j <= i; j++)
		line[j] = buffer[j];
	return (line);
}

static int	append_line(char ***grid, int *height, char *line)
{
	char	**new_grid;
	int		i;

	new_grid = malloc(sizeof(char *) * (*height + 2));
	if (!new_grid)
		return (-1);
	for (i = 0; i < *height; i++)
		new_grid[i] = (*grid)[i];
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

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (-1);

	data->map.grid = NULL;
	data->map.height = 0;
	data->map.width = 0;

	while ((line = get_next_line_simple(fd)) != NULL)
	{
		if (append_line(&data->map.grid, &data->map.height, line) == -1)
		{
			close(fd);
			return (-1);
		}
		int len = (int)strlen(line);
		if (len > data->map.width)
			data->map.width = len;
	}

	close(fd);

	if (data->map.height == 0)
		return (-1);

	return (0);
}
