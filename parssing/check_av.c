/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_av.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:09:24 by aayad             #+#    #+#             */
/*   Updated: 2025/07/19 15:52:27 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int check_is_cub(char *file)
{
	char	*ext;
	char	*filename;

	if (!file)
		return (1);
	filename = ft_strrchr(file, '/');
	if (filename)
		filename++;
	else
		filename = file;

	if (ft_strlen(filename) < 5)
		return (1);

	ext = ft_strrchr(filename, '.');
	if (!ext)
		return (1);
	if (ext[1] == 'c' && ext[2] == 'u' && ext[3] == 'b' && ext[4] == '\0')
		return (0);
	return (1);
}
 
int check_file(char *file)
{
    int fd;

	if (check_is_cub(file))
		return (ft_putendl_fd(ERR_NOT_CUB, 2), 1);
    fd = open(file, O_RDONLY);
    if (fd == -1)
        return (ft_putendl_fd(ERR_OPEN_FAIL, 2),1);
    close (fd);
    fd  = open(file, O_DIRECTORY);
    if (fd >= 0)
        return (ft_putendl_fd(ERR_IS_DIR, 2), close(fd), 1);
    return (0);
}

int parss(t_game *game, char **av)
{
    if (check_file(av[1]))
        return (1);
    info_parss(av[1], game);
    if ((read_map_info(game, game->formap.file) == PARSE_FAILURE))
		return (destroy_data(game), 1);
    if (check_game_is_valid(game) == PARSE_FAILURE)
        return (destroy_data(game), 1);
    // print_map(game->formap.file);/// remove this dont forget.../ debag
    // print_textures(&game->fortex); /// debag
    // if (game->fortex.F) // debag
	//         printf("\nF color: R=%d G=%d B=%d\n",game->fortex.F[0], game->fortex.F[1], game->fortex.F[2]);
    // if (game->fortex.C) // debag
	//         printf("C color: R=%d G=%d B=%d\n\n", game->fortex.C[0], game->fortex.C[1], game->fortex.C[2]);
    // print_map_pur(game->formap.map); // debagz
	return (0);
}
