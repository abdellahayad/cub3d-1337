/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:43 by aayad             #+#    #+#             */
/*   Updated: 2025/09/03 09:37:22 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# ifndef BONUS
#  define BONUS 0
# endif

# include <fcntl.h>
# include <string.h>
# include <stdio.h>
# include <math.h>
# include <mlx.h>
# include "./get_next_line/get_next_line.h"

# define USSAGE_ERROR "Error: Usage: ./cube <map_file>\n"
# define CUB3D_ERROR "cub3d : error"
# define ERROR_MALLOC "Error : Failed to allocated"
# define  ERROR_INIT "Error: Failed to initialize game."
# define EMPTY_LINE "Error :Empty line inside map"
# define INVALID_LINE "Error: Invalid line in map file"
# define ERROR_BORDER "Error : Missing border"
# define INVALID_CHAR "Error : Map contains invalid characters"
# define ERR_NOT_CUB "Error: File must have a .cub extension"
# define ERR_OPEN_FAIL "Error opening file"
# define ERR_IS_DIR "Error: File is a directory"
# define ERR_TEX_PATH "Error: Invalid texture path"
# define ERR_TEX_COLOR "Error: Invalid texture color"
# define ERR_GEN_MAP "Error: Failed to generate map"
# define ERR_TILE_SAFETY "Error: Unsafe tile detected in map"
# define ERR_BORDER_INVALID "Error: Map borders are invalid"
# define ERR_NO_PLAYER "Error: No valid player position found"
# define ERR_MISSING_MAP "Error: Missing map!"
# define ERR_EMPTY "Error: impty file.cub"
# define ERR_TEX_NORTH "Error: Invalid north texture"
# define ERR_TEX_SOUTH "Error: Invalid south texture"
# define ERR_TEX_WEST "Error: Invalid west texture"
# define ERR_TEX_EAST "Error: Invalid east texture"
# define ERR_MISSING_TEX "Error: missing texture path (NO, SO, WE, or EA)"
# define ERR_MISSING_COLOR "Error: missing ceiling or floor color"



# define WIN_X 2000
# define WIN_Y 1200
# define move_speed 6.0
# define rotate_speed 0.02
# define TEX_COUNT 5



#define FOV_ANGLE 60 * (M_PI / 180)
#define RAY_STEP (FOV_ANGLE / WIN_X)
#define MAX_DEPTH 4
# define TILE_SIZE 64
#define COLLISION_BUFFER 5

// for mini map
#define MINI_MAP_SCALE 5


// for mouss 
#define sensitivity 0.003

typedef struct s_formap
{
	char		dir; // N , S , W , E
	int			fd;
	int			hei;
	int			wid;
	int			x;
	int			y;
	int			end_of_map;
	int			count;
	char 		*path;
	char		**map2;
	char		**file;
	char		**map;
}	t_formap;

typedef struct s_teximg
{
	int		bpp;
	int		line_len;
	int		width;
	int		height;
	int		endian;
	int		current_frame;
	int		frame_counter;
	int		h[2];
	int		w[2];
	char	*addr;
	void	*img;
	void    *frames[2];
}	t_teximg;

typedef struct s_fortex
{
	char			*NO;
	char			*SO;
	char			*WE;
	char			*EA;
	int				*F;
	int				*C;
	int				*width;
	int				*height;
	unsigned long	c_hex;
	unsigned long	f_hex;
	int				**texture;
}				t_fortex;

typedef struct s_texinfo
{
	int		id;
	int		width;
	int		height;
	int		*texture;
	double	tex_x;
	double	tex_y;
	double	step;
}	t_texinfo;


typedef struct s_player
{
	int		move_dir;
	int		move_side;
	int		turn;
	int		is_down;
	double	x;
	double	y;
	double	rotate;
}				t_player;

typedef struct s_ray
{
	int		hit_vertical;
	int		is_down;
	int		is_up;
	int		is_right;
	int		is_left;
	double	dist;
	double	hit_x;
	double	hit_y;
	double	wall_height;
	double	wall_top_pixel;
	double	wall_bottom_pixel;
}	t_ray;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_fortex	fortex;
	t_formap	formap;
	t_teximg	teximg;
	t_teximg	screen;
	t_player	player;
	t_texinfo	texinfo;
}	t_game;

typedef enum e_parse_status
{
	PARSE_CONTINUE = 0,
	PARSE_SUCCESS = 1,
	PARSE_FAILURE = -1,
	PARSE_BREAK = 2
}	t_parse_status;

char	*get_next_line(int fd);
int		check_file(char *file);
size_t	ft_strlen(const char *str);
void	ft_putstr_fd(char *s, int fd);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
int		parss(t_game *game, char **av);
void	ft_putendl_fd(char *s, int fd);
void	destroy_tab(void **tab);
int		destroy_data(t_game *game);
int		info_parss(char *file, t_game *game);
void	init_info_map(t_formap *formap);
void	init_fortex(t_fortex *fortex);
void	init_img(t_teximg *teximg);
void	init_info(t_game *game);
char	*ft_strcpy(char *dst, const char *src);
int		read_map_info(t_game *game, char **map);
int		extract_texture_color(t_fortex *fortex, char *line);
void	free_fortex(t_fortex *fortex);
int		ft_isdigit(int c);
int		ft_isprint(int c);
char	*ft_strdup(const char *s1);
int		ft_whitespace(char c);
char	**ft_split(char const *s, char c);
int		ft_atoi(const char *str);
char	*ft_strrchr(const char *s, int c);
int		generate_map(t_formap *formap, char **map, int r);
size_t	big_map_line(t_formap *formap, int r);
int		check_game_is_valid(t_game *game);
int		is_valid_char(char c);
int		check_border_map(t_formap *formap);
int		is_mapch(char c);
int		check_texture_format(t_game *game);
void	*ft_calloc(size_t count, size_t size);
int		is_file_blank(char **file);
int		init_texture(t_game *game, t_teximg *tex, const char *path);
char	**make_rectangular_map(char **map);
int		is_texture_line(char *line, int c);
void	free_textures(t_game *game);
int		ft_digit(char *str);
int		is_player(char c);
int		assign_floor_color(t_fortex *fortex, int *rgb);
int		assign_ceiling_color(t_fortex *fortex, int *rgb);
int		game_loop(t_game *game);
void	raycasting(t_game *game);
double	vertical(t_game *game, double ray_angle, t_ray *ray);
double	horizontal(t_game *game, double ray_angle, t_ray *ray);
double	dist_between_two(double ax, double ay, double px, double py);
int		has_wall_at(t_game *game, double x, double y);
double	normalize_angle(double angle);
void	update_player_pos(t_game *game);
int		can_move(t_game *game, double newX, double newY);
void	my_mlx_pixel_put(t_game *game, int x, int y, int color);
t_ray	init_ray(t_game *game, double ray_angle);
void	clean_exit(t_game *game);
void	draw_wall_slice(t_game *game, int x, t_ray *ray);
void	safe_destroy_image(void *mlx, void **img);

///=======debg========
void	print_textures(t_fortex *fortex);
void	print_map(char **map);
void	print_map_pur(char **map);

#endif