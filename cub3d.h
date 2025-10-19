#ifndef CUB3D_H
# define CUB3D_H

# include "minilibx-linux/mlx.h"
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <string.h>
# include <math.h>


# define WINDOW_WIDTH 1600
# define WINDOW_HEIGHT 900
# define ESC_KEY 65307
# define KEY_S 115
# define KEY_D 100
# define KEY_Z 122
# define KEY_Q 113
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_UP 65362
# define KEY_DOWN 65364

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

typedef struct s_textures
{
	void	*north_img;
	void	*south_img;
	void	*west_img;
	void	*east_img;
	void	*door_img;
}	t_textures;
typedef struct s_data
{
	void		*mlx_ptr;
	void		*win_ptr;
	void		*img_ptr;
	char		*img_data;
	t_map		map;
	t_textures	textures;
	int			camera_changed;
}	t_data;


void	free_all(t_data *data);

#endif