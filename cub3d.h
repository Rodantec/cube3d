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

typedef struct s_keys
{
	int	w_pressed;
	int	s_pressed;
	int	a_pressed;
	int	d_pressed;
	int	left_pressed;
	int	right_pressed;
	int	up_pressed;
	int	down_pressed;
}	t_keys;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

typedef struct s_ray
{
	double	camera_x;
	double	ray_dir_x;
	double	ray_dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	perp_wall_dist;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
}	t_ray;

typedef struct s_draw_params
{
	int		x;
	int		draw_start;
	int		draw_end;
	int		color;
}	t_draw_params;


typedef struct s_data
{
	void		*mlx_ptr;
	void		*win_ptr;
	void		*img_ptr;
	char		*img_data;
	int			bits_per_pixel;
	int			line_length;
	int			endian;
	t_map		map;
	t_textures	textures;
	t_keys		keys;
	t_player	player;
	int			camera_changed;
}	t_data;

/* Fonctions pour la gestion */
void	free_all(t_data *data);
int		handle_key_press(int keysym, t_data *data);
int		handle_close(t_data *data);
int		handle_key_release(int keysym, t_data *data);
void	render_3d_view(t_data *data);
int	load_map(const char *filename, t_data *data);
void	init_player(t_player *player);

/*raycasting*/
void	calc_perp_wall_dist(t_ray *ray, t_data *data);
void	perform_dda(t_ray *ray, t_data *data);
void	calc_step_and_side_dist(t_ray *ray, t_data *data);
void	init_ray(t_ray *ray, t_data *data, int x);
void	put_pixel_to_image(t_data *data, int x, int y, int color);
#endif
