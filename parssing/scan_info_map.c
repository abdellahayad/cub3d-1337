/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scan_info_map.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 08:46:49 by aayad             #+#    #+#             */
/*   Updated: 2025/07/17 09:07:33 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int check_eof_map(t_formap  *formap)
{
    int     j;
    
    if (!formap || !formap->map)
        return (PARSE_FAILURE);
    while (formap->file[formap->end_of_map])
    {
        j = 0;
        while (formap->file[formap->end_of_map][j])
        {
            if (!ft_whitespace(formap->file[formap->end_of_map][j]))
                return (PARSE_FAILURE);
            j++;
        }
        formap->end_of_map++;
    }
    return (PARSE_SUCCESS);
}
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
    if (!line[0] || !line[1] || !ft_whitespace(line[2]))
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
        return (PARSE_FAILURE);
    return (PARSE_SUCCESS);
} 

static int extract_map_info(t_game *game, char **map, int r, int c)
{
    while (map[r][c] == ' ' || map[r][c] == '\t' || map[r][c] == '\n')
        c++;
    if (!map[r][c])
        return (PARSE_CONTINUE);
    if ((map[r][c] == 'N' && map[r][c + 1] == 'O') ||
        (map[r][c] == 'S' && map[r][c + 1] == 'O') ||
        (map[r][c] == 'W' && map[r][c + 1] == 'E') ||
        (map[r][c] == 'E' && map[r][c + 1] == 'A'))
    {
        if (extract_texture_path(&game->fortex, map[r]) == PARSE_FAILURE)
            return (PARSE_FAILURE);
    }
    else if (map[r][c] == 'F' || map[r][c] == 'C')
    {
        if (extratc_texture_color(&game->fortex, map[r]) == PARSE_FAILURE)
            return (PARSE_FAILURE);
    }
    else if (ft_isdigit(map[r][c]))
    {
        if (generate_map(&game->formap, map, r) == PARSE_FAILURE)
            return (PARSE_FAILURE); // error messge
        return (PARSE_SUCCESS);
    }
    return (PARSE_BREAK);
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
                return (PARSE_FAILURE);
            else if (status == PARSE_SUCCESS)
            {
                printf("check_eof_map: end_of_map = %d\n", game->formap.end_of_map);
                if (check_eof_map(&game->formap) == PARSE_FAILURE)
                    return (ft_putendl_fd(invalid_map, 2), PARSE_FAILURE);
                return (PARSE_SUCCESS);
            }
            c++;
        }
        r++;
    }
    return (PARSE_SUCCESS);
}
