#include "cub3d.h"

void    init_info_map(t_formap *formap)
{
    formap->file = NULL;
    formap->path = NULL;
    formap->fd = 0;
    formap->count = 0;
}