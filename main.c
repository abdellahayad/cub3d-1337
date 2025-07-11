#include "cub3d.h"

int main(int ac, char **av)
{
    t_game  game;
    if (ac != 2)
        return (1); // error msg
    inti_game(&game);
    if (!parss(&game, av))
        return (1);
}
