/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:05:50 by aayad             #+#    #+#             */
/*   Updated: 2025/07/18 17:06:34 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parssing_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 11:05:50 by aayad             #+#    #+#             */
/*   Updated: 2025/07/17 16:19:45 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	find_player_position(t_formap *formap)
{
	int	i, j;
	int	count = 0;

	i = 0;
	while (i < formap->HEI)
	{
		j = 0;
		while (formap->map[i][j])
		{
			if (formap->map[i][j] == 'N' || formap->map[i][j] == 'S' ||
				formap->map[i][j] == 'E' || formap->map[i][j] == 'W')
			{
				formap->dir = formap->map[i][j]; 
				formap->x = j;
				formap->y = i; 
				count++;
			}
			j++;
		}
		i++;
	}
	if (count != 1)
		return (PARSE_FAILURE);
	return (PARSE_SUCCESS);
}

static int	check_surroundings(t_formap *formap, int i, int j)
{
	int	len;

	if (i <= 0 || i >= formap->HEI - 1)
		return (PARSE_FAILURE);
	len = ft_strlen(formap->map[i]);
	if (j <= 0 || j >= len - 1)
		return (PARSE_FAILURE);

	if (formap->map[i - 1][j] == ' ')
		return (PARSE_FAILURE);
	if (formap->map[i + 1][j] == ' ')
		return (PARSE_FAILURE);
	if (formap->map[i][j - 1] == ' ')
		return (PARSE_FAILURE);
	if (formap->map[i][j + 1] == ' ')
		return (PARSE_FAILURE);

	return (PARSE_SUCCESS);
}


static  int check_tile_safety(t_formap *formap)
{
    int     i;
    int     j;

    i = 1;
    while (i < (formap->HEI - 1))
    {
        j = 1;
        while (formap->map[i][j] != '\0')
        {
            if (is_mapch(formap->map[i][j])
                && check_surroundings(formap, i, j) == PARSE_FAILURE)
                return (PARSE_FAILURE);
            j++;
        }
        i++;
    }
    return (PARSE_SUCCESS);
}

static  int is_forbiden_char(t_formap *formap)
{
    int     i;
    int     j;
    
    i = 0;
    while (formap->map[i])
    {
        j = 0;
        while (formap->map[i][j])
        {
            if (!is_valid_char(formap->map[i][j]))
			{
				ft_putendl_fd(invalid_char, 2);
				return (PARSE_FAILURE);
			}
            j++;
        }
        i++;
    }
    return (PARSE_SUCCESS);
}

int check_game_is_valid(t_game *game)
{
    if (!game || !game->formap.map)
        return (PARSE_FAILURE);
    if (is_forbiden_char(&game->formap) == PARSE_FAILURE)
        return (ft_putendl_fd(ERR_FORBIDDEN_CHAR, 2), PARSE_FAILURE);
    if (check_tile_safety(&game->formap) == PARSE_FAILURE)
        return (ft_putendl_fd(ERR_TILE_SAFETY, 2), PARSE_FAILURE);
    if (check_border_map(&game->formap) == PARSE_FAILURE)
        return (ft_putendl_fd(ERR_BORDER_INVALID, 2), PARSE_FAILURE);
    if (find_player_position(&game->formap) == PARSE_FAILURE)
        return (ft_putendl_fd(ERR_NO_PLAYER, 2), PARSE_FAILURE);
    return (PARSE_SUCCESS);
}
