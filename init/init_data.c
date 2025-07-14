#include "cub3d.h"

void init_fortex(t_fortex *fortex)
{
    fortex->NO = NULL;
    fortex->SO = NULL;
    fortex->WE = NULL;
    fortex->EA = NULL;
    fortex->F = 0;
    fortex->C = 0;
}
void    init_info_map(t_formap *formap)
{
    formap->file = NULL;
    formap->path = NULL;
    formap->fd = 0;
    formap->count = 0;
}