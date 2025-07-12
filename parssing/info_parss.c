#include "cub3d.h"

// static void	fill_tab(int row, int column, int i, t_data *data)
// {
// 	char	*line;

// 	line = get_next_line(data->mapinfo.fd);
// 	while (line != NULL)
// 	{
// 		data->mapinfo.file[row] = ft_calloc(ft_strlen(line) + 1, sizeof(char));
// 		if (!data->mapinfo.file[row])
// 		{
// 			err_msg(NULL, ERR_MALLOC, 0);
// 			return (free_tab((void **)data->mapinfo.file));
// 		}
// 		while (line[i] != '\0')
// 			data->mapinfo.file[row][column++] = line[i++];
// 		data->mapinfo.file[row++][column] = '\0';
// 		column = 0;
// 		i = 0;
// 		free(line);
// 		line = get_next_line(data->mapinfo.fd);
// 	}
// 	data->mapinfo.file[row] = NULL;
// }
// void	parse_data(char *path, t_data *data)
// {
// 	int		row;
// 	int		i;
// 	size_t	column;

// 	i = 0;
// 	row = 0;
// 	column = 0;
// 	data->mapinfo.line_count = get_number_of_lines(path);
// 	data->mapinfo.path = path;
// 	data->mapinfo.file = ft_calloc(data->mapinfo.line_count \
// 			+ 1, sizeof(char *));
// 	if (!(data->mapinfo.file))
// 	{
// 		err_msg(NULL, ERR_MALLOC, 0);
// 		return ;
// 	}
// 	data->mapinfo.fd = open(path, O_RDONLY);
// 	if (data->mapinfo.fd < 0)
// 		err_msg(path, strerror(errno), FAILURE);
// 	else
// 	{
// 		fill_tab(row, column, i, data);
// 		close(data->mapinfo.fd);
// 	}
// }
static void    get_map(char *file, t_game *game)
{
    char    *line;
    int     i;
    int     r;
    int     c;

    i = 0;
    r = 0;
    c = 0;
    while ((line = get_next_line(game->formap.fd)))
    {
        i = 0;
        game->formap.file[r] = malloc((ft_strlen(line) + 1) * sizeof(char));
        if (!game->formap.file[r])
        {
            ft_putendl_fd(error_malloc, 2);
            return (destroy_tab((void **)game->formap.file));
        }
        while (line[i] != '\0')
            game->formap.file[r][c++] = line[i++];
        game->formap.file[r][c] = '\0';
        free(line);
        c = 0;
        r ++;
    }
    game->formap.file[r] = NULL; 
}

static int     count_line(char *file)
{
    int     fd;
    int     count;
    char    *line;

    fd = open(file, O_RDONLY);
    if (fd < 0)
         return (-1);
    count = 0;
    while ((line = get_next_line(fd)))
    {
        count++;
        free(line);
    }
    close(fd);
    return (count);
}
int info_parss(char *file, t_game *game)
{
    game->formap.path = file;
    game->formap.count = count_line(file);
    if (game->formap.count == -1)
        return (ft_putendl_fd(error_oepn_file, 2), 2);
    game->formap.file = malloc(game->formap.count + 1 * sizeof(char *));
    if (!game->formap.file)
        return (ft_putendl_fd(error_malloc, 2), 2);
    game->formap.fd = open(file, O_RDONLY);
    if (game->formap.fd < 0)
        return (ft_putendl_fd(error_oepn_file, 2), 2);
    get_map(file, game);
    close(game->formap.fd);
    return (0);
}
