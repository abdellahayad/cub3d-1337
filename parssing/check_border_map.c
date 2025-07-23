#include "../cub3d.h"

static int check_side_borders(char **map)
{
	int i;
	int len;

	i = 0;
	while (map[i])
	{
		len = ft_strlen(map[i]);
		while (len > 0 && map[i][len - 1] == ' ')
			len--;
		if (len < 2 || map[i][len - 2] != '1')
			return (PARSE_FAILURE);
		if (map[i][0] != '1' && map[i][0] != ' ')
			return (PARSE_FAILURE);
		i++;
	}
	return (PARSE_SUCCESS);
}

static  int     check_top_and_bottom_rows(t_formap *formap)
{
    int     j;
    char    *top;
    char    *bottom;

    top = formap->map[0];
    bottom = formap->map[formap->HEI - 1];
    j = 0;
    while (top[j] != '\n' && top[j])
    {
        if (top[j] != '1' && top[j] != ' ')
            return (PARSE_FAILURE);
        j++;
    }
    j = 0;
    while (bottom[j])
    {
        if (bottom[j] != '1' && bottom[j] != ' ')
            return (PARSE_FAILURE);
        j++;
    }
    return (PARSE_SUCCESS);
}

int     check_border_map(t_formap *formap)
{
    if (check_top_and_bottom_rows(formap) == PARSE_FAILURE)
        return (PARSE_FAILURE);
    if (check_side_borders(formap->map) == PARSE_FAILURE)
        return (PARSE_FAILURE);
    return (PARSE_SUCCESS);
}