/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:56 by aayad             #+#    #+#             */
/*   Updated: 2025/07/31 11:44:28 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	*load_xpm_image(t_game *game, char *path)
{
	t_teximg	teximg;
	int			*buffer;
	int			*src;
	int			i;
	int			j;

	init_texture(game, &teximg, path);
	buffer = ft_calloc(1, sizeof(*buffer) * teximg.width * teximg.height);
	if (!buffer)
		return (NULL);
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
	// mlx_put_image_to_window(game->mlx, game->win, teximg.img, 0, 0);
	mlx_destroy_image(game->mlx, teximg.img);
	return (buffer);
}


int		init_game(t_game *game)
{
	int		i;

	game->mlx = mlx_init();
	if (!game->mlx)
		return (PARSE_FAILURE);
	game->win = mlx_new_window(game->mlx, WIN_X, WIN_Y, "cub3d");
	if (!game->win)
		return (PARSE_FAILURE);
	game->fortex.texture = malloc(TEX_COUNT * sizeof(*game->fortex.texture));
	if (!game->fortex.texture)
		return (PARSE_FAILURE);
	i = 0;
	while (i < TEX_COUNT)
		game->fortex.texture[i++] = NULL;
	game->fortex.texture[0] = load_xpm_image(game, game->fortex.NO); 
	game->fortex.texture[1] = load_xpm_image(game, game->fortex.SO);
	game->fortex.texture[2] = load_xpm_image(game, game->fortex.WE);
	game->fortex.texture[3] = load_xpm_image(game, game->fortex.EA);
	return (PARSE_SUCCESS);
}

int	esc(int esc, t_game *game)
{
	(void)game;
	if (esc == 53)
	{
		// destroy_data(game);
		exit (0);
	}
	return (0);
}
void f(){system("leaks cub3D");} // for leaks

int main(int ac, char **av)
{
	// atexit(f); // for leaks2
	t_game  game;

	if (ac != 2)
		return (ft_putstr_fd(ussage_error, 2), 1);
	init_info(&game);
	if (parss(&game, av))
		return (1);
	if (init_game(&game) == PARSE_FAILURE)
		return (destroy_data(&game), 1);
	mlx_key_hook(game.win, esc, &game);
	mlx_loop(game.mlx);
	destroy_data(&game);
	return (0);
}