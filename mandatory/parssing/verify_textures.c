/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verify_textures.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:32:51 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:10:33 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static unsigned long	convert_rgb_to_hex(int *rgb)
{
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

static int	check_is_xpm(char *path)
{
	char	*ext;
	char	*filename;

	if (!path)
		return (1);
	filename = ft_strrchr(path, '/');
	if (filename)
		filename++;
	else
		filename = path;
	if (ft_strlen(filename) < 5)
		return (1);
	ext = ft_strrchr(filename, '.');
	if (!ext)
		return (1);
	if (ext[1] == 'x' && ext[2] == 'p' && ext[3] == 'm' && ext[4] == '\0')
		return (0);
	return (1);
}

static int	check_texture_file(char *path)
{
	int	fd;

	if (check_is_xpm(path) == 1)
		return (1);
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (1);
	close (fd);
	fd = open(path, O_DIRECTORY);
	if (fd >= 0)
		return (close(fd), 1);
	return (0);
}

static int	check_texture_path(t_fortex *fortex)
{
	if (check_texture_file(fortex->no) == 1)
		return (ft_putendl_fd(ERR_TEX_NORTH, 2), PARSE_FAILURE);
	if (check_texture_file(fortex->so) == 1)
		return (ft_putendl_fd(ERR_TEX_SOUTH, 2), PARSE_FAILURE);
	if (check_texture_file(fortex->we) == 1)
		return (ft_putendl_fd(ERR_TEX_WEST, 2), PARSE_FAILURE);
	if (check_texture_file(fortex->ea) == 1)
		return (ft_putendl_fd(ERR_TEX_EAST, 2), PARSE_FAILURE);
	return (PARSE_SUCCESS);
}

int	check_texture_format(t_game *game)
{
	if (is_file_blank(game->formap.file))
		return (ft_putendl_fd(ERR_EMPTY, 2), PARSE_FAILURE);
	if (!game->fortex.no || !game->fortex.so
		|| !game->fortex.we || !game->fortex.ea)
		return (ft_putendl_fd(ERR_MISSING_TEX, 2), PARSE_FAILURE);
	if (!game->fortex.c || !game->fortex.f)
		return (ft_putendl_fd(ERR_MISSING_COLOR, 2), PARSE_FAILURE);
	if (check_texture_path(&game->fortex) == PARSE_FAILURE)
		return (PARSE_FAILURE);
	game->fortex.c_hex = convert_rgb_to_hex(game->fortex.c);
	game->fortex.f_hex = convert_rgb_to_hex(game->fortex.f);
	return (PARSE_SUCCESS);
}
