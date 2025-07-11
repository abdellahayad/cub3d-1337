#include "cub3d.h"

int info_parss(char *file, t_game *game)
{
    game->formap.fd = open(file, O_RDONLY);
    if (game->formap.fd == -1)
        
}