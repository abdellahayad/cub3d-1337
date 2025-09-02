/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:09:41 by aayad             #+#    #+#             */
/*   Updated: 2025/09/01 12:15:12 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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
	if (fortex->F)
		free(fortex->F);
	if (fortex->C)
		free(fortex->C);
	if (fortex->NO)
		free(fortex->NO);
	if (fortex->SO)
		free(fortex->SO);
	if (fortex->WE)
		free(fortex->WE);
	if (fortex->EA)
		free(fortex->EA);
	fortex->F = NULL;
	fortex->C = NULL;
	fortex->NO = NULL;
	fortex->SO = NULL;
	fortex->WE = NULL;
	fortex->EA = NULL;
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


void safe_destroy_image(void *mlx, void **img)
{
    if (img && *img) {
        mlx_destroy_image(mlx, *img);
        *img = NULL;
    }
}

void clean_exit(t_game *game)
{
    if (!game)
        exit(EXIT_FAILURE);

	safe_destroy_image(game->mlx, &(game->screen.img));
	// safe_destroy_image(game->mlx, &(game->teximg.img));
    if (game->win)
        mlx_destroy_window(game->mlx, game->win);

    destroy_data(game);

    exit(EXIT_FAILURE);
}
