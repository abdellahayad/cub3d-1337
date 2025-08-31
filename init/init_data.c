/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:08:43 by aayad             #+#    #+#             */
/*   Updated: 2025/08/30 18:24:22 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void init_fortex(t_fortex *fortex)
{
	fortex->NO = NULL;
	fortex->SO = NULL;
	fortex->WE = NULL;
	fortex->EA = NULL;
	fortex->F = 0;
	fortex->C = 0;
}

void    init_img(t_teximg *teximg)
{
	teximg->img = NULL;
	teximg->addr = NULL;
	teximg->bpp = 0;
	teximg->line_len = 0;
	teximg->width = 0;
	teximg->height = 0;
	teximg->endian = 0;
}

void    init_info_map(t_formap *formap)
{
	formap->map = NULL;
	formap->map2 = NULL;
	formap->file = NULL;
	formap->path = NULL;
	formap->fd = 0;
	formap->count = 0;
	formap->HEI = 0;
	formap->WID = 0;
	formap->end_of_map = 0;
	formap->dir = 0;
	formap->x = 0;
	formap->y = 0;
}

void    init_info(t_game *game)
{
	init_info_map(&game->formap);
	init_fortex(&game->fortex);
	init_img(&game->teximg);
}
int init_texture(t_game *game, t_teximg *tex, const char *path)
{
	tex->img = mlx_xpm_file_to_image(game->mlx, (char *)path,
									 &tex->width, &tex->height);
	if (!tex->img)
		clean_exit(game);
	tex->addr = mlx_get_data_addr(tex->img,
								  &tex->bpp, &tex->line_len, &tex->endian);
	if (!tex->addr)
	{
		mlx_destroy_image(game->mlx, tex->img);
		clean_exit(game);
	}
	return (1);
}

