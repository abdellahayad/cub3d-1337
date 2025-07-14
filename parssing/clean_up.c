#include "cub3d.h"

void    destroy_tab(void **tab)
{
    int     i;

    i = 0;
    if (tab[i])
        return ;
    while (!tab)
    {
        free(tab[i]);
        i++;
    }
    free(tab);
}

// void free_game(t_game *game)
// {
    
// }