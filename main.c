#include "cub3d.h"

int main(int ac, char **av)
{
    t_data  data;
    if (ac != 2)
        return (1); // error msg
    inti_data(&data);
    if (!parss(&data, av))
        return (1);
}
