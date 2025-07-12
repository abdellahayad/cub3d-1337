#include "cub3d.h"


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
int info_parss(char *file, t_game *game)
{
    game->formap.fd = open(file, O_RDONLY);
    if (game->formap.fd < 0)
        return(1); // error message
}