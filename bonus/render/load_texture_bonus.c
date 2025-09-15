/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 09:59:53 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:06:15 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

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

static void	init_textures_null(int **textures, int count)
{
	int	i;

	i = 0;
	while (i < count)
		textures[i++] = NULL;
}

int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (PARSE_FAILURE);
	game->win = mlx_new_window(game->mlx, WIN_X, WIN_Y, "cub3d");
	if (!game->win)
		return (PARSE_FAILURE);
	game->fortex.texture = malloc(TEX_COUNT * sizeof(int *));
	if (!game->fortex.texture)
		return (clean_exit(game), PARSE_FAILURE);
	game->fortex.height = malloc(TEX_COUNT * sizeof(int));
	if (!game->fortex.height)
		return (clean_exit(game), PARSE_FAILURE);
	game->fortex.width = malloc(TEX_COUNT * sizeof(int));
	if (!game->fortex.width)
		return (clean_exit(game), PARSE_FAILURE);
	init_textures_null(game->fortex.texture, TEX_COUNT);
	load_texture(game, game->fortex.no, 0);
	load_texture(game, game->fortex.so, 1);
	load_texture(game, game->fortex.we, 2);
	load_texture(game, game->fortex.ea, 3);
	init_player(game);
	return (PARSE_SUCCESS);
}
