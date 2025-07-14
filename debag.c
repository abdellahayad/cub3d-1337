#include "cub3d.h"

void print_textures(t_fortex *fortex)
{
    printf("NO: %s\n", fortex->NO ? fortex->NO : "(null)");
    printf("SO: %s\n", fortex->SO ? fortex->SO : "(null)");
    printf("WE: %s\n", fortex->WE ? fortex->WE : "(null)");
    printf("EA: %s\n", fortex->EA ? fortex->EA : "(null)");
}