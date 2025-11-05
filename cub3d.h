/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rodantec <rodantec@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:54:41 by rodantec          #+#    #+#             */
/*   Updated: 2025/11/05 14:30:16 by rodantec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "minilibx-linux/mlx.h"
# include "libft/libft.h"
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <string.h>
# include <math.h>

# define WINDOW_WIDTH       1200
# define WINDOW_HEIGHT      800

# define ESC_KEY            65307
# define KEY_W              119
# define KEY_A              97
# define KEY_S              115
# define KEY_D              100
# define KEY_LEFT           65363
# define KEY_RIGHT          65361

# define MOVE_SPEED         0.03
# define ROT_SPEED          0.03
# define COLLISION_MARGIN   0.2

# define SUCCESS            0
# define FAILURE            1

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

typedef struct s_texture_img
{
	void	*img;
	int		*addr;
	int		width;
	int		height;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_texture_img;

typedef struct s_textures
{
	t_texture_img	north;
	t_texture_img	south;
	t_texture_img	west;
	t_texture_img	east;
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
	char	dir;
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	int		has_moved;
	int		move_x;
	int		move_y;
	int		rotate;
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
	int		line_height;
	int		draw_start;
	int		draw_end;
	double	wall_x;
}	t_ray;

typedef struct s_draw_params
{
	int	x;
	int	draw_start;
	int	draw_end;
	int	color;
	int	tex_x;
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
	int			win_width;
	int			win_height;
	t_map		map;
	t_textures	textures;
	char		*north_path;
	char		*south_path;
	char		*west_path;
	char		*east_path;
	int			floor_color;
	int			ceiling_color;
	t_keys		keys;
	t_player	player;
	t_ray		ray;
	int			**texture_pixels;
}	t_data;

/* all */
void	free_all(t_data *data);
int		handle_key_press(int keysym, t_data *data);
int		handle_key_release(int keysym, t_data *data);
int		handle_close(t_data *data);
void	render_3d_view(t_data *data);
int		load_map(const char *filename, t_data *data);
int		init_player(t_data *data);
int		init_textures(t_data *data);
char	*ft_strncpy(char *dest, const char *src, size_t n);

/* raycasting */
void	init_ray(t_ray *ray);
void	calc_step_and_side_dist(t_ray *ray, t_data *data);
void	perform_dda(t_ray *ray, t_data *data);
void	calc_perp_wall_dist(t_ray *ray, t_data *data);
void	put_pixel_to_image(t_data *data, int x, int y, int color);
int		raycasting(t_data *data);

/* render */
void	render_images(t_data *data);
int		render(t_data *data);

/* texture_buffer */
void	init_texture_pixels(t_data *data);
void	free_texture_pixels(t_data *data);

/* move */
int		game_loop(t_data *data);
void	move_player(t_data *data);
void	rotate_player(t_data *data);
int		get_texture_color(t_texture_img *tex, int x, int y);

/* draw_wall */
void	draw_wall_line(t_data *data, t_draw_params *p, \
			t_ray *ray, t_texture_img *tex);
t_texture_img	*choose_texture(t_data *data, t_ray *ray);
void	calc_texture_x(t_data *data, t_texture_img *tex, \
			t_ray *ray, t_draw_params *p);
void	draw_wall(t_data *data, t_draw_params *p, t_ray *ray);

#endif
