#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include <mlx.h>


# define ussage_error "Usage: ./cube <map_file>\n"
# define cub3d_error "cub3d : error"
# define error_oepn_file "Error: Failed to open file"
# define error_malloc "Error : Failed to allocated"

typedef struct s_formap
{
	int		fd;
	int		count;
	char	**file;
	char 	*path;

} 				t_formap;

typedef struct  s_game
{
	char	**map;
	void	*mlx;
	void	*win;
	t_formap formap;
}               t_game;



void    init_data(t_game *data);
char	*get_next_line(int fd);
int     check_file(char *file, t_game *data);
size_t	ft_strlen(const char *str);
void	ft_putstr_fd(char *s, int fd);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
int 	parss(t_game *data, char **av);
void	ft_putendl_fd(char *s, int fd);
void    destroy_tab(void **tab);
int		info_parss(char *file, t_game *game);

#endif