#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include "../libft/libft.h"


typedef struct s_formap
{
	int		fd;
	int		count;
	char	*file;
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

#endif