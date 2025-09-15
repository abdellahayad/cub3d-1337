/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:56 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:04:40 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	init_player(t_game *game)
{
	game->screen.img = mlx_new_image(game->mlx, WIN_X, WIN_Y);
	if (!game->screen.img)
		clean_exit(game);
	game->screen.addr = mlx_get_data_addr(game->screen.img,
			&game->screen.bpp, &game->screen.line_len, &game->screen.endian);
	if (!game->screen.addr)
		clean_exit(game);
	game->screen.width = WIN_X;
	game->screen.height = WIN_Y;
	game->player.x = (game->formap.x + 0.5) * TILE_SIZE;
	game->player.y = (game->formap.y + 0.5) * TILE_SIZE;
	game->player.move_dir = 0;
	game->player.turn = 0;
	if (game->formap.dir == 'N')
		game->player.rotate = 270 * (M_PI / 180);
	else if (game->formap.dir == 'S')
		game->player.rotate = 90 * (M_PI / 180);
	else if (game->formap.dir == 'W')
		game->player.rotate = 180 * (M_PI / 180);
	else if (game->formap.dir == 'E')
		game->player.rotate = 0 * (M_PI / 180);
}

void	my_put_pixel(t_game *game, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIN_X || y >= WIN_Y)
		return ;
	dst = game->screen.addr
		+ (y * game->screen.line_len + x * (game->screen.bpp / 8));
	*(unsigned int *)dst = color;
}

int	valid_macro(void)
{
	if (WIN_X > 2500 || WIN_Y > 1400 || WIN_X <= 0 || WIN_Y <= 0)
		return (ft_putendl_fd("invalide size of window", 2), 1);
	if (MOVE_SPEED > 100 || MOVE_SPEED < 0)
		return (ft_putendl_fd("invalide move speed", 2), 1);
	if (ROTATE_SPEED > 10 || ROTATE_SPEED < 0)
		return (ft_putendl_fd("invalide rotate speed", 2), 1);
	if (FOV_ANGLE != 60)
		return (ft_putendl_fd("invalide fov", 2), 1);
	if (TEX_COUNT != 5)
		return (ft_putendl_fd("invalide tex count", 2), 1);
	if (COLLISION_BUFFER != 5)
		return (ft_putendl_fd("invalide COLLISION_BUFFER", 2), 1);
	if (TILE_SIZE > 128 || TILE_SIZE < 32)
		return (ft_putendl_fd("invalide tile size", 2), 1);
	return (0);
}

int	close_window(t_game *game)
{
	clean_exit(game);
	return (0);
}

int	main(int ac, char **av)
{
	t_game	game;

	if (ac != 2)
		return (ft_putstr_fd(USSAGE_ERROR, 2), 1);
	if (valid_macro())
		return (2);
	init_info(&game);
	if (parss(&game, av))
		return (1);
	if (init_game(&game) == PARSE_FAILURE)
		return (destroy_data(&game), 1);
	mlx_hook(game.win, 2, 0, keypress, &game);
	mlx_hook(game.win, 3, 1, key_release, &game);
	mlx_hook(game.win, 17, 0, close_window, &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_put_image_to_window(game.mlx, game.win, game.screen.img, 0, 0);
	mlx_loop(game.mlx);
	destroy_data(&game);
	return (0);
}
