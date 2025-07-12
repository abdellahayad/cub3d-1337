#include "cub3d.h"

int    init_game(t_game *game)
{
    game->mlx = mlx_init();
    if (!game->mlx)
        return 1;
    game->win = mlx_new_window(game->mlx, WIN_X, WIN_Y, "Cub3D");
    if (!game->win)
        return 1;
    return (0);
}

int main(int ac, char **av)
{
    t_game  game;

    if (ac != 2)
        return (ft_putstr_fd(ussage_error, 2), 1);
    if (init_game(&game))
        return (1);
    if (!parss(&game, av))
        return (1);
    // mlx_hook()    i dont know ho is better mlx hook or mlx key hook
    mlx_loop(game.mlx);
}
