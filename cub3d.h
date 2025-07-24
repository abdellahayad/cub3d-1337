/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:43 by aayad             #+#    #+#             */
/*   Updated: 2025/07/23 18:53:06 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <string.h>
# include <stdio.h>
# include <mlx.h>
# include "./get_next_line/get_next_line.h"

# define ussage_error "Error: Usage: ./cube <map_file>\n"
# define cub3d_error "cub3d : error"
# define error_malloc "Error : Failed to allocated"
# define  error_init "Error: Failed to initialize game."
# define empty_line "Error :Empty line inside map"
# define invalid_map "Error: Invalid line in map file"
# define error_border "Error : Missing border"
# define invalid_char "Error : Map contains invalid characters"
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



# define WIN_X 1000
# define WIN_Y 800
#define TEX_COUNT 5

typedef struct s_formap
{
	int		fd;
	int		HEI;
	int		WID;
	int		count;
	char	**file;
	char 	*path;
	int		end_of_map;
	char		**map;
	char	dir; // N , S , W , E
	int		x;
	int		y;

} 				t_formap;

typedef struct s_teximg
{
	void	*img;
	int		*addr;
	int		bpp;
	int		line_len;
	int		width;
	int		height;
	int		endian;
}	t_teximg;

typedef struct s_fortex
{
	char	*NO;
	char	*SO;
	char	*WE;
	char	*EA;
	int		*F;
	int		*C;
	int		**texture;
	unsigned long C_HEX;
	unsigned long F_HEX;
}				t_fortex;
typedef struct  s_game
{
	void		*mlx;
	void		*win;
	t_fortex 	fortex;
	t_formap	formap;
	t_teximg	teximg;
}               t_game;

typedef enum e_parse_status
{
	PARSE_CONTINUE = 0,
	PARSE_SUCCESS = 1,
	PARSE_FAILURE = -1,
	PARSE_BREAK = 2
}	t_parse_status;

char	*get_next_line(int fd);
int     check_file(char *file);
size_t	ft_strlen(const char *str);
void	ft_putstr_fd(char *s, int fd);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
int 	parss(t_game *game, char **av);
void	ft_putendl_fd(char *s, int fd);
void    destroy_tab(void **tab);
int		destroy_data(t_game *game);
int		info_parss(char *file, t_game *game);
void    init_info_map(t_formap *formap);
void	init_fortex(t_fortex *fortex);
void    init_img(t_teximg *teximg);
void    init_info(t_game *game);
char	*ft_strcpy(char *dst, const char *src);
int     read_map_info(t_game *game, char **map);
int     extratct_texture_color(t_fortex *fortex, char *line);
void	free_fortex(t_fortex *fortex);
int		ft_isdigit(int c);
int		ft_isprint(int c);
char	*ft_strdup(const char *s1);
int		ft_whitespace(char c);
char	**ft_split(char const *s, char c);
int		ft_atoi(const char *str);
char	*ft_strrchr(const char *s, int c);
int     generate_map(t_formap  *formap, char **map, int r);
size_t	big_map_line(t_formap *formap, int r);
int		check_game_is_valid(t_game *game);
int		is_valid_char(char c);
int     check_border_map(t_formap *formap);
int		is_mapch(char c);
int     check_texture_format(t_game *game);
void	*ft_calloc(size_t count, size_t size);
int		is_file_blank(char **file);
int		init_texture(void *mlx, t_teximg *tex, const char *path);



///=======debg========
void print_textures(t_fortex *fortex);
void print_map(char **map);
void print_map_pur(char **map);


#endif