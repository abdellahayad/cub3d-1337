/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:09:41 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:08:00 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	destroy_tab(void **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

void	free_fortex(t_fortex *fortex)
{
	if (fortex->f)
		free(fortex->f);
	if (fortex->c)
		free(fortex->c);
	if (fortex->no)
		free(fortex->no);
	if (fortex->so)
		free(fortex->so);
	if (fortex->we)
		free(fortex->we);
	if (fortex->ea)
		free(fortex->ea);
	fortex->f = NULL;
	fortex->c = NULL;
	fortex->no = NULL;
	fortex->so = NULL;
	fortex->we = NULL;
	fortex->ea = NULL;
}

void	free_map(t_game *game)
{
	if (game->formap.fd > 0)
		close(game->formap.fd);
	if (game->formap.file)
		destroy_tab((void **)game->formap.file);
	if (game->formap.map)
		destroy_tab((void **)game->formap.map);
	if (game->formap.map2)
		destroy_tab((void **)game->formap.map2);
}

int	destroy_data(t_game *game)
{
	free_textures(game);
	free_fortex(&game->fortex);
	free_map(game);
	return (PARSE_FAILURE);
}

void	clean_exit(t_game *game)
{
	if (!game)
		exit(EXIT_FAILURE);
	safe_destroy_image(game->mlx, &(game->screen.img));
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	destroy_data(game);
	exit(EXIT_FAILURE);
}
