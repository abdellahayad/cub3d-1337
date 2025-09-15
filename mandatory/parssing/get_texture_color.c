/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_texture_color.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:05 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:09:59 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	contains_non_digit(char *str)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (ft_isdigit(str[i]) == 0)
			return (0);
		i++;
	}
	return (1);
}

static int	*convert_rgb_strings_to_ints(char **rgb_split, int *rgb)
{
	int	i;
	int	value;

	i = 0;
	while (i < 3)
	{
		if (contains_non_digit(rgb_split[i]) == 0)
			return (free(rgb), NULL);
		if (ft_strlen(rgb_split[i]) > 3)
			return (free(rgb), NULL);
		value = ft_atoi(rgb_split[i]);
		if (value < 0 || value > 255)
			return (free(rgb), NULL);
		rgb[i] = value;
		i++;
	}
	return (rgb);
}

static int	is_validformat(char *line)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	if (!line || !line[i])
		return (PARSE_FAILURE);
	while (line[i])
	{
		if (line[i] == ',')
			count++;
		i++;
	}
	if (count != 2)
		return (PARSE_FAILURE);
	return (PARSE_SUCCESS);
}

static int	*get_rgb_color(char *line)
{
	char	**rgb_split;
	int		*rgb;
	int		i;

	rgb_split = ft_split(line, ',');
	if (!rgb_split)
		return (NULL);
	i = 0;
	while (ft_digit(rgb_split[i]))
		i++;
	if (i != 3)
		return (destroy_tab((void **)rgb_split), NULL);
	rgb = malloc(sizeof(int) * 3);
	if (!rgb)
		return (destroy_tab((void **)rgb_split), NULL);
	if (!convert_rgb_strings_to_ints(rgb_split, rgb))
		return (destroy_tab((void **)rgb_split), NULL);
	destroy_tab((void **)rgb_split);
	return (rgb);
}

int	extract_texture_color(t_fortex *fortex, char *line)
{
	int		*rgb;
	char	type;
	int		i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (line[i] != 'F' && line[i] != 'C')
		return (PARSE_FAILURE);
	type = line[i];
	i++;
	if (line[i] != ' ' && line[i] != '\t')
		return (PARSE_FAILURE);
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	if (is_validformat(line + i) == PARSE_FAILURE)
		return (PARSE_FAILURE);
	rgb = get_rgb_color(line + i);
	if (!rgb)
		return (PARSE_FAILURE);
	if (type == 'F')
		return (assign_floor_color(fortex, rgb));
	else
		return (assign_ceiling_color(fortex, rgb));
}

