#include "cub3d.h"

static char   *texture(char *line)
{
    int     start;
    int     end;
    int     i;
    char    *path;

    start = 0;
    while (line[start] == ' ' || line[start] == '\t')
        start++;
    end = start;
    while (line[end] && line[end] != ' ' && line[end] != '\t' && line[end] != '\n')
        end++;
    path = malloc(end - start + 1);
    if (!path)
        return (NULL);
    i = 0;
    while (start < end)
        path[i++] = line[start++];
    path[i++] = '\0';
    while (line[end] == ' ' || line[end] == '\t')
        end++;
    if (line[end] && line[end] != '\n')
        return (free(path), NULL);
    return (path);
}

static int extract_texture_path(t_fortex *fortex, char *line)
{
    char    *path;

    while (*line == ' ' || *line == '\t')
        line++;
    if (!line[0] || !line[1] || !ft_isspace(line[2]))
        return (PARSE_FAILURE);
    path = texture(line + 2);
    if (!path)
        return (PARSE_FAILURE);
    if (line[0] == 'N' && line[1] == 'O' && !fortex->NO)
        fortex->NO = path;
    else if (line[0] == 'S' && line[1] == 'O' && !fortex->SO)
        fortex->SO = path;
    else if (line[0] == 'W' && line[1] == 'E' && !fortex->WE)
        fortex->WE = path;
    else if (line[0] == 'E' && line[1] == 'A' && !fortex->EA)
        fortex->EA = path;
    else
        return (free(path), PARSE_FAILURE);
    return (PARSE_SUCCESS);
}

static int     extract_map_info(t_game *game, char **map, int r, int c)
{
    while (map[r][c] == ' ' || map[r][c] == '\t' || map[r][c] == '\n')
        c++;
    if (!map[r][c])
        return (PARSE_CONTINUE);
    if (ft_isprint(map[r][c]) && !ft_isdigit(map[r][c]))
    {
        if (map[r][c] && ft_isprint(map[r][c + 1]) && !ft_isdigit(map[r][c + 1]))
        {
            if (extract_texture_path(&game->fortex, map[r]) == PARSE_FAILURE)
                return (PARSE_FAILURE); // return error message
        }
        else
        {
            puts("here");
            if (extratc_texture_color(&game->fortex, map[r]) == PARSE_FAILURE)
                return (PARSE_FAILURE);
        }
        return (PARSE_BREAK);
    }
    return (PARSE_CONTINUE);
}

int     read_map_info(t_game *game, char **map)
{
    int     r;
    int     c;
    int     status;

    r = 0;
    while (map[r])
    {
        c = 0;
        while (map[r][c])
        {
            status = extract_map_info(game, map, r, c);
            if (status == PARSE_BREAK)
                break ;
            else if (status == PARSE_FAILURE)
                return (10);
            c++;
        }
        r++;
    }
    return (PARSE_SUCCESS);
}
// static t_parse_status	ignore_whitespaces_get_info(t_data *data, char **map, int i, int j)
// {
// 	while (map[i][j] == ' ' || map[i][j] == '\t' || map[i][j] == '\n')
// 		j++;

// 	if (!map[i][j])
// 		return (PARSE_CONTINUE);

// 	char current = map[i][j];
// 	char next = map[i][j + 1];

// 	if (ft_isprint(current) && !ft_isdigit(current))
// 	{
// 		if (next && ft_isprint(next) && !ft_isdigit(next))
// 		{
// 			if (fill_direction_textures(&data->texinfo, map[i], j) == -1)
// 				return (err_msg(data->mapinfo.path, ERR_TEX_INVALID, PARSE_FAILURE));
// 		}
// 		else
// 		{
// 			if (fill_color_textures(data, &data->texinfo, map[i], j) == -1)
// 				return (PARSE_FAILURE);
// 		}
// 		return (PARSE_BREAK);
// 	}
// 	else if (ft_isdigit(current))
// 	{
// 		if (create_map(data, map, i) == -1)
// 			return (err_msg(data->mapinfo.path, ERR_INVALID_MAP, PARSE_FAILURE));
// 		return (PARSE_SUCCESS);
// 	}
// 	return (PARSE_CONTINUE);
// }


// int	*set_rgb_colors(char *line)
// {
// 	char	**rgb_split;
// 	int		*rgb;
// 	int		count;

// 	rgb_split = ft_split(line, ',');
// 	if (!rgb_split)
// 		return (NULL);

// 	count = 0;
// 	while (rgb_split[count])
// 		count++;
// 	if (count != 3)
// 		return (free_tab(rgb_split), NULL);

// 	rgb = malloc(sizeof(int) * 3);
// 	if (!rgb)
// 		return (free_tab(rgb_split), NULL);

// 	if (!copy_into_rgb_array(rgb_split, rgb))
// 		return (free_tab(rgb_split), NULL);

// 	free_tab(rgb_split);
// 	return (rgb);
// }

// int	*parse_rgb_values(char **rgb_strs, int *rgb)
// {
// 	int	i;
// 	int	value;

// 	i = 0;
// 	while (i < 3)
// 	{
// 		if (no_digit(rgb_strs[i]))
// 			return (free(rgb), NULL);

// 		value = ft_atoi(rgb_strs[i]);
// 		if (value < 0 || value > 255)
// 			return (free(rgb), NULL);

// 		rgb[i++] = value;
// 	}
// 	return (rgb);
// }

// bool contains_non_digit(const char *str)
// {
// 	int	i = 0;

// 	if (!str || !str[0])
// 		return (true); // string فارغ أو NULL

// 	while (str[i])
// 	{
// 		if (!ft_isdigit(str[i]))
// 			return (true);
// 		i++;
// 	}
// 	return (false);
// }