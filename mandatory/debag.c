#include "cub3d.h"


void print_textures(t_fortex *fortex)
{
    printf("NO: %s\n", fortex->NO ? fortex->NO : "(null)");
    printf("SO: %s\n", fortex->SO ? fortex->SO : "(null)");
    printf("WE: %s\n", fortex->WE ? fortex->WE : "(null)");
    printf("EA: %s\n", fortex->EA ? fortex->EA : "(null)");
}

void print_map(char **map) // remove after finish
{
    int i = 0;
    if (!map)
    {
        printf("Map is NULL\n");
        return;
    }
    while (map[i])
    {
        printf("[%d]: %s\n", i, map[i]);
        i++;
    }
}

void print_map_pur(char **map)
{
    int i = 0;

    if (!map)
        return;
    while (map[i])
    {
        printf("%s", map[i]);
        i++;
    }
    printf("\n");
}