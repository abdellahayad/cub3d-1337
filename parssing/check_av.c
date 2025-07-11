#include "../cub3d.h"

int check_is_cub(char *file)
{
    int len;
    int i;
    int count;

    len = strlen(file); // CHANGE TO FT_STRLEN
    i = 0;
    count = 0;
    if (len < 5)
        return (1);
    while (file[i] && file[i + 3])
    {
        if (file[i] == '.' &&
            file[i+1] == 'c' &&
            file[i+2] == 'u' &&
            file[i+3] == 'b')
        {
            count++;
            i += 4;
        }
        else
            i++;
    }
    if (count == 1 && strncmp(file + len - 4, ".cub", 4) == 0) // change to ft_strncmp
        return (0);
    return (1);
}  

int check_file(char *file, t_data *data)
{
    int fd;

	if (!check_is_cub(file))
		return (1); // return error message
    fd = open(file, O_RDONLY);
    if (fd == -1)
        return (1);  // return error message
    close (fd);
    fd  = open(file, __O_DIRECTORY);
    if (fd >= 0)
        return (close(fd), 1); // return error message
    return (0);
}

int parss(t_data *data, char **av)
{
    if (!check_file(av[1], &data))
        return (1);
    info_parss(av[1], &data);
	return (0);
}
