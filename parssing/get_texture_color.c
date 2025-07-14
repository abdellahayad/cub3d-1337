#include "cub3d.h"

static int  contains_non_digit(char *str)
{
    int     i;

    if (!str || !str[0])
        return (1);
    i = 0;
    while (str[i])
    {
        if (!ft_isdigit(str[i]))
            return (1);
        i++;
    }
    return (0);
}

static int     *convert_rgb_strings_to_ints(char **rgb_split, int *rgb)
{
    int     i;
    int     value;

    i = 0;
    while (i < 3)
    {
        if (contains_non_digit(rgb_split[i]))
            return (free(rgb), NULL);
        value = ft_atoi(rgb_split[i]);
        if (value < 0 || value > 255)
            return (free(rgb), NULL);
        rgb[i++] = value;
    }
    return (rgb);
}

static int     *get_rgb_color(char *line)
{
    char    **rgb_split;
    int     *rgb;
    int     i;

    rgb_split = ft_split(line, ',');
    if (!rgb_split)
        return (NULL);
    i = 0;
    while (rgb_split[i])
        i++;
    if (i != 3)
        return (destroy_tab((void **)rgb_split), NULL);
    rgb = malloc(sizeof(int) * 3);
    if (!rgb)
        return (destroy_tab((void **)rgb_split), NULL);
    if (!convert_rgb_strings_to_ints(rgb_split, rgb))
        return (destroy_tab((void **)rgb_split), NULL);
    destroy_tab((void **)rgb_split);
    return (rgb);
}

int     extratc_texture_color(t_fortex *fortex, char *line)
{
    int     *rgb;
    int     i;

    i = 0;
    while (line[i] == ' ' || line[i] == '\t')
        i++;
    if (line[i] != 'F' && line[i] != 'C')
        return (PARSE_FAILURE);
    if (line[i + 1] && ft_isprint(line[i + 1]))
		return (PARSE_FAILURE);
    rgb = get_rgb_color(line + i + 1);
    if (!rgb)
        return (PARSE_FAILURE);
    if (line[i] == 'F')
    {
        if (fortex->F)
            return (free(rgb), PARSE_FAILURE);
        fortex->F = rgb;
    }
    else if (line[i] == 'C')
    {
        if (fortex->C)
            return (free(rgb), PARSE_FAILURE);
        fortex->C = rgb;
    }
    return (PARSE_SUCCESS);
}
