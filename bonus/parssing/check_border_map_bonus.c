/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_border_map.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:33:35 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:05:10 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	check_side_borders(char **map)
{
	int	i;
	int	start;
	int	end;

	i = 0;
	while (map[i])
	{
		start = 0;
		while (map[i][start] == ' ')
			start++;
		end = ft_strlen(map[i]) - 1;
		while (end > 0 && (map[i][end] == ' ' || map[i][end] == '\n'))
			end--;
		if (map[i][start] != '1' || map[i][end] != '1')
			return (PARSE_FAILURE);
		i++;
	}
	return (PARSE_SUCCESS);
}

static int	check_top_and_bottom_rows(t_formap *formap)
{
	int		j;
	char	*top;
	char	*bottom;

	top = formap->map[0];
	bottom = formap->map[formap->hei - 1];
	j = 0;
	while (top[j] != '\n' && top[j])
	{
		if (top[j] != '1' && top[j] != ' ')
			return (PARSE_FAILURE);
		j++;
	}
	j = 0;
	while (bottom[j])
	{
		if (bottom[j] != '1' && bottom[j] != ' ' && bottom[j] != '\n')
			return (PARSE_FAILURE);
		j++;
	}
	return (PARSE_SUCCESS);
}

int	check_border_map(t_formap *formap)
{
	if (check_top_and_bottom_rows(formap) == PARSE_FAILURE)
		return (PARSE_FAILURE);
	if (check_side_borders(formap->map) == PARSE_FAILURE)
		return (PARSE_FAILURE);
	return (PARSE_SUCCESS);
}
