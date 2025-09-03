/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:08:43 by aayad             #+#    #+#             */
/*   Updated: 2025/09/03 09:42:46 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void	*ft_memset(void *b, int c, size_t len)
{
	unsigned char	*tmp;
	size_t			i;

	tmp = b;
	i = 0;
	while (i < len)
	{
		tmp[i] = (unsigned char)c;
		i++;
	}
	return (b);
}

void	init_info(t_game *game)
{
	ft_memset(game, 0, sizeof(t_game));
	ft_memset(&game->formap, 0, sizeof(t_formap));
	ft_memset(&game->player, 0, sizeof(t_player));
	ft_memset(&game->fortex, 0, sizeof(t_fortex));
	ft_memset(&game->teximg, 0, sizeof(t_teximg));
	ft_memset(&game->screen, 0, sizeof(t_teximg));
	ft_memset(&game->texinfo, 0, sizeof(t_texinfo));
}

int	init_texture(t_game *game, t_teximg *tex, const char *path)
{
	tex->img = mlx_xpm_file_to_image(game->mlx, (char *)path,
			&tex->width, &tex->height);
	if (!tex->img)
		clean_exit(game);
	tex->addr = mlx_get_data_addr(tex->img,
			&tex->bpp, &tex->line_len, &tex->endian);
	if (!tex->addr)
	{
		mlx_destroy_image(game->mlx, tex->img);
		clean_exit(game);
	}
	return (1);
}
