#include "cub3d.h"


void    init_game(t_game *game)
{
	init_info_map(&game->formap);
	init_fortex(&game->fortex);
}

int main(int ac, char **av)
{
	t_game  game;

	if (ac != 2)
		return (ft_putstr_fd(ussage_error, 2), 1);
	init_game(&game);
	if (parss(&game, av))
		return (1);
}
