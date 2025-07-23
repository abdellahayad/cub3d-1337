/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:09:41 by aayad             #+#    #+#             */
/*   Updated: 2025/07/23 10:01:03 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void    destroy_tab(void **tab)
{
    int i;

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

void free_map(t_game *game)
{
	if (game->formap.fd > 0)
		close(game->formap.fd);
	if (game->formap.file)
		destroy_tab((void **)game->formap.file);
	if (game->formap.map)
		destroy_tab((void **)game->formap.map);
}

int	destroy_data(t_game *game)
{
	free_fortex(&game->fortex);
	free_map(game);
	return (PARSE_FAILURE);
}

int	init_texture(void *mlx, t_teximg *tex, const char *path)
{
	tex->img = mlx_xpm_file_to_image(mlx, (char *)path, &tex->width, &tex->height);
	if (tex->img == NULL)
		exit (1);  // free and print error!
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp, &tex->line_len, 0);
	return (1);
}
