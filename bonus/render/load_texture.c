/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 09:59:53 by aayad             #+#    #+#             */
/*   Updated: 2025/09/09 09:59:54 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int	*load_xpm_image(t_game *game, char *path)
{
	t_teximg	teximg;
	int			*buffer;
	int			*src;
	int			i;
	int			j;

	init_texture(game, &teximg, path);
	buffer = ft_calloc(1, sizeof(*buffer) * teximg.width * teximg.height);
	if (!buffer)
		clean_exit(game);
	src = (int *)teximg.addr;
	i = 0;
	while (i < teximg.height)
	{
		j = 0;
		while (j < teximg.width)
		{
			buffer[i * teximg.width + j] = src[i * (teximg.line_len / 4) + j];
			j++;
		}
		i++;
	}
	game->teximg = teximg;
	mlx_destroy_image(game->mlx, teximg.img);
	return (buffer);
}

static void	load_texture(t_game *game, char *path, int index)
{
	game->fortex.texture[index] = load_xpm_image(game, path);
	game->fortex.height[index] = game->teximg.height;
	game->fortex.width[index] = game->teximg.width;
}

int	init_game(t_game *game)
{
	int	i;

	game->mlx = mlx_init();
	if (!game->mlx)
		return (PARSE_FAILURE);
	game->win = mlx_new_window(game->mlx, WIN_X, WIN_Y, "cub3d");
	if (!game->win)
		return (PARSE_FAILURE);
	game->fortex.texture = malloc(TEX_COUNT * sizeof(int *));
	game->fortex.height = malloc(TEX_COUNT * sizeof(int));
	game->fortex.width = malloc(TEX_COUNT * sizeof(int));
	if (!game->fortex.texture || !game->fortex.height || !game->fortex.width)
		clean_exit(game);
	i = 0;
	while (i < TEX_COUNT)
		game->fortex.texture[i++] = NULL;
	load_texture(game, game->fortex.no, 0);
	load_texture(game, game->fortex.so, 1);
	load_texture(game, game->fortex.we, 2);
	load_texture(game, game->fortex.ea, 3);
	init_player(game);
	return (PARSE_SUCCESS);
}
