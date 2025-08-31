/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   info_parss.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:16 by aayad             #+#    #+#             */
/*   Updated: 2025/08/30 15:49:16 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void get_map(t_game *game)
{
    char *line;
    int r = 0;

    while ((line = get_next_line(game->formap.fd)))
    {
        game->formap.file[r] = malloc(ft_strlen(line) + 1);
        if (!game->formap.file[r])
        {
            ft_putendl_fd(error_malloc, 2);
            destroy_tab((void **)game->formap.file);
            free(line);
            return;
        }
        ft_strcpy(game->formap.file[r], line);
        free(line);
        r++;        
    }
    game->formap.file[r] = NULL;
}


static int     count_line(char *file)
{
    int     fd;
    int     count;
    char    *line;

    fd = open(file, O_RDONLY);
    if (fd < 0)
         return (-1);
    count = 0;
    while ((line = get_next_line(fd)))
    {
        count++;
        free(line);
    }
    close(fd);
    return (count);
}

int info_parss(char *file, t_game *game)
{
    game->formap.path = file;

    game->formap.count = count_line(file);
    if (game->formap.count == -1)
        return (ft_putendl_fd(ERR_OPEN_FAIL, 2), 2);
    game->formap.file = malloc((game->formap.count + 1) * sizeof(char *));
    if (!game->formap.file)
        return (ft_putendl_fd(error_malloc, 2), 2);

    game->formap.fd = open(file, O_RDONLY);
    if (game->formap.fd < 0)
        return (ft_putendl_fd(ERR_OPEN_FAIL, 2), 2);
    get_map(game);
    close(game->formap.fd);
    return (0);
}

