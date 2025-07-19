/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:56 by aayad             #+#    #+#             */
/*   Updated: 2025/07/19 14:47:48 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"


void    init_game(t_game *game)
{
	init_info_map(&game->formap);
	init_fortex(&game->fortex);
}
void f(){system("leaks cub3d");} // for leaks

int main(int ac, char **av)
{
	// atexit(f); // for leaks2
	t_game  game;

	if (ac != 2)
		return (ft_putstr_fd(ussage_error, 2), 1);
	init_game(&game);
	if (parss(&game, av))
		return (1);
	destroy_data(&game);
	return (0);
}
