/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:09:55 by aayad             #+#    #+#             */
/*   Updated: 2025/07/23 10:57:48 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int count_lines(char **map, int r, t_formap *formap)
{
    int start_index;
    int j;

    if (!formap || !map || !map[r])
        return (0);
    start_index = r;
    while (map[r])
    {
        j = 0;
        while (map[r][j] && ft_whitespace(map[r][j]))
            j++;
        // if (map[r][j] != '1')
        //     break;
        r++;
    }
    formap->end_of_map = r;
    return (r - start_index);
}
int get_game_map(t_formap *formap, int r)
{
	int	i;

	i = 0;
	while (i < formap->HEI)
	{
		formap->map[i] = ft_strdup(formap->file[r]);
		if (!formap->map[i])
			return (ft_putendl_fd(error_malloc, 2), PARSE_FAILURE);
		i++;
		r++;
	}
	formap->map[i] = NULL;
	return (PARSE_SUCCESS);
}

int generate_map(t_formap *formap, char **map, int r)
{
    formap->HEI = count_lines(map, r, formap);
    formap->map = malloc(sizeof(char *) * (formap->HEI + 1));
    if (!formap->map)
        return (ft_putendl_fd(error_malloc, 2), PARSE_FAILURE);
    formap->WID = big_map_line(formap, r);
	if (get_game_map(formap, r) == PARSE_FAILURE)
		return (PARSE_FAILURE);
    return (PARSE_SUCCESS);
}
