/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parss.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:33 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:05:48 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

size_t	big_map_line(t_formap *formap, int r)
{
	size_t	big_line;

	big_line = ft_strlen(formap->file[r]);
	while (formap->file[r])
	{
		if (ft_strlen(formap->file[r]) > big_line)
			big_line = ft_strlen(formap->file[r]);
		r++;
	}
	return (big_line);
}

void	free_textures(t_game *game)
{
	int	i;

	if (!game->fortex.texture)
		return ;
	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->fortex.texture[i])
		{
			free(game->fortex.texture[i]);
			game->fortex.texture[i] = NULL;
		}
		i++;
	}
	free(game->fortex.texture);
	if (game->teximg.img)
		game->fortex.texture = NULL;
	free(game->fortex.height);
	free(game->fortex.width);
	game->fortex.height = NULL;
	game->fortex.width = NULL;
}

int	ft_digit(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	assign_floor_color(t_fortex *fortex, int *rgb)
{
	if (fortex->f)
		return (free(rgb), PARSE_FAILURE);
	fortex->f = rgb;
	return (PARSE_SUCCESS);
}

int	assign_ceiling_color(t_fortex *fortex, int *rgb)
{
	if (fortex->c)
		return (free(rgb), PARSE_FAILURE);
	fortex->c = rgb;
	return (PARSE_SUCCESS);
}
