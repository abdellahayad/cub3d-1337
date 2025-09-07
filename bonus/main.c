/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:56 by aayad             #+#    #+#             */
/*   Updated: 2025/09/07 11:00:07 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_put_pixel(t_game *game, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIN_X || y >= WIN_Y)
		return ;
	dst = game->screen.addr
		+ (y * game->screen.line_len + x * (game->screen.bpp / 8));
	*(unsigned int *)dst = color;
}

int	mouse_move(int x, int y, t_game *game)
{
	static int	last_x;	
	int			dx;

	(void)y;
	if (x < 0 || x >= WIN_X)
	{
		last_x = -1;
		return (0);
	}
	if (last_x == -1)
	{
		last_x = x;
		return (0);
	}
	dx = x - last_x;
	last_x = x;
	game->player.rotate += SENS * dx;
	if (game->player.rotate > 2 * M_PI)
		game->player.rotate -= 2 * M_PI;
	else if (game->player.rotate < 0)
		game->player.rotate += 2 * M_PI;
	return (0);
}

void	init_frame(t_teximg *img, t_game *game)
{
	img->frames[0] = mlx_xpm_file_to_image(game->mlx,
			"textures/1.xpm", &img->w[0], &img->h[0]);
	img->frames[1] = mlx_xpm_file_to_image(game->mlx,
			"textures/2.xpm", &img->w[1], &img->h[1]);
	img->current_frame = 0;
	img->frame_counter = 0;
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
	if (SENS != 0.003)
		return (ft_putendl_fd("invalide fov", 2), 1);
	if (TEX_COUNT != 5)
		return (ft_putendl_fd("invalide tex count", 2), 1);
	if (COLLISION_BUFFER != 5)
		return (ft_putendl_fd("invalide COLLISION_BUFFER", 2), 1);
	if (TILE_SIZE > 128 || TILE_SIZE < 32)
		return (ft_putendl_fd("invalide tile size", 2), 1);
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
	init_frame(&game.teximg, &game);
	mlx_hook(game.win, 2, 0, keypress, &game);
	mlx_hook(game.win, 3, 1, key_release, &game);
	mlx_hook(game.win, 6, 6, mouse_move, &game);
	mlx_loop_hook(game.mlx, game_loop, &game);
	mlx_put_image_to_window(game.mlx, game.win, game.screen.img, 0, 0);
	mlx_loop(game.mlx);
	destroy_data(&game);
	return (0);
}
