#include "cub3d.h"

void    ft_putstr_fd(char *str, int fd)
{
    if (str)
        write(fd, str, strlen(str)); // ft_strlen
}

int    init_game(t_game *game)
{
    game->mlx = mlx_init();
    if (!game->mlx)
        return 1;
    game->win = mlx_new_window(game->mlx, 1000, 800, "Cub3D");
    return (0);
}

int main(int ac, char **av)
{
    t_game  game;
    if (ac != 2)
        return (ft_putstr_fd("Usage: ./cube <map_file>\n", 2), 1);
    if (init_game(&game))
        return (1);
    if (!parss(&game, av))
        return (1);
    mlx_loop(game.mlx);
}
