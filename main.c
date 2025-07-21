/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:56 by aayad             #+#    #+#             */
/*   Updated: 2025/07/21 16:59:53 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (PARSE_FAILURE);
	game->win = mlx_new_window(game->mlx, WIN_X, WIN_Y, "cub3d");
	if (!game->win)
		return (PARSE_FAILURE);
	
	return (PARSE_SUCCESS);
}

void    init_info(t_game *game)
{
	init_info_map(&game->formap);
	init_fortex(&game->fortex);
}

int	esc(int esc, t_game *game)
{
	if (esc == 53)
	{
		destroy_data(game);
		exit (0);
	}
	return (0);
}
void f(){system("leaks cub3d");} // for leaks

int main(int ac, char **av)
{
	atexit(f); // for leaks2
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
