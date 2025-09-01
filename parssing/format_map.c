/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   format_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 19:52:22 by aayad             #+#    #+#             */
/*   Updated: 2025/09/01 11:16:22 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void	free_map(char **map, int rows)
{
	int	i;

	i = 0;
	while (i < rows)
	{
		free(map[i]);
		i++;
	}
	free(map);
}

static void	fill_map_line(char *new_line, char *old_line, int max_width)
{
	int	j;
	int	line_len;
	int	has_newline;

	line_len = strlen(old_line);
	has_newline = (line_len > 0 && old_line[line_len - 1] == '\n');
	if (has_newline)
		line_len--;
	j = 0;
	while (j < line_len)
	{
		if (old_line[j] == ' ')
			new_line[j] = '1';
		else
			new_line[j] = old_line[j];
		j++;
	}
	while (j < max_width)
	{
		new_line[j] = '1';
		j++;
	}
	// if (has_newline)
	// 	new_line[j++] = '\n';
	new_line[j] = '\0';
}

static void	get_dimensions(char **map, int *height, int *max_width)
{
	int	j;

	*height = 0;
	*max_width = 0;
	while (map[*height])
	{
		j = strlen(map[*height]);
		if (j > *max_width)
			*max_width = j;
		(*height)++;
	}
}

char	**make_rectangular_map(char **map)
{
	int		i;
	int		height;
	int		max_width;
	char	**new_map;

	get_dimensions(map, &height, &max_width);
	new_map = malloc(sizeof(char *) * (height + 1));
	if (!new_map)
		return (NULL);
	i = 0;
	while (i < height)
	{
		new_map[i] = malloc(sizeof(char) * (max_width + 1));
		if (!new_map[i])
		{
			free_map(new_map, i);
			return (NULL);
		}
		fill_map_line(new_map[i], map[i], max_width);
		i++;
	}
	new_map[i] = NULL;
	return (new_map);
}
