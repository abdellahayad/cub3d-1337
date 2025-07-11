#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>


typedef struct s_formap
{
	int		fd;
	int		count;
	char	*file;
	char 	*path;

} 				t_formap;

typedef struct  s_data
{
	char **map;
	t_formap fomap;
}               t_data;



void    init_data(t_data *data);
char	*get_next_line(int fd);
int     check_file(char *file, t_data *data);

#endif