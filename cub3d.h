#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <string.h>
# include <stdio.h>
# include <mlx.h>
# include "./get_next_line/get_next_line.h"

# define ussage_error "Usage: ./cube <map_file>\n"
# define cub3d_error "cub3d : error"
# define error_oepn_file "Error: Failed to open file"
# define error_malloc "Error : Failed to allocated"
# define  error_init "Error: Failed to initialize game."
# define WIN_X 1000
# define WIN_Y 800

typedef struct s_formap
{
	int		fd;
	int		HEI;
	int		WID;
	int		count;
	char	**file;
	char 	*path;

} 				t_formap;

typedef struct s_fortex
{
	char	*NO;
	char	*SO;
	char	*WE;
	char	*EA;
	int		*F;
	int		*C;
}				t_fortex;
typedef struct  s_game
{
	char		**map;
	void		*mlx;
	void		*win;
	t_fortex 	fortex;
	t_formap	formap;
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
int		info_parss(char *file, t_game *game);
void    init_info_map(t_formap *formap);
void	init_fortex(t_fortex *fortex);
char	*ft_strcpy(char *dst, const char *src);
int     read_map_info(t_game *game, char **map);
int     extratc_texture_color(t_fortex *fortex, char *line);
int		ft_isdigit(int c);
int		ft_isprint(int c);
int		ft_isspace(char c);
char	**ft_split(char const *s, char c);
int		ft_atoi(const char *str);



///=======debg========
void print_textures(t_fortex *fortex);


#endif