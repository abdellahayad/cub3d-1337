/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:28:22 by mohidbel          #+#    #+#             */
/*   Updated: 2025/09/15 11:06:11 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	init_info_ray(t_ray *ray, double ray_angle)
{
	ft_memset(ray, 0, sizeof(t_ray));
	ray->is_down = ray_angle > 0 && ray_angle < M_PI;
	ray->is_up = !ray->is_down;
	ray->is_right = ray_angle < (0.5 * M_PI) || ray_angle > (1.5 * M_PI);
	ray->is_left = !ray->is_right;
}

t_ray	init_ray(t_game *game, double ray_angle)
{
	t_ray	ray;
	t_ray	horz_ray;
	t_ray	vert_ray;
	double	corrected_dist;

	init_info_ray(&ray, ray_angle);
	vert_ray = ray;
	horz_ray = ray;
	if (horizontal(game, ray_angle, &horz_ray)
		< vertical(game, ray_angle, &vert_ray))
		ray = horz_ray;
	else
		ray = vert_ray;
	corrected_dist = ray.dist * cos(ray_angle - game->player.rotate);
	ray.wall_height = (TILE_SIZE / corrected_dist)
		* ((WIN_X / 2) / tan((FOV_ANGLE * (M_PI / 180)) / 2));
	ray.wall_top_pixel = (WIN_Y / 2) - (ray.wall_height / 2);
	ray.wall_bottom_pixel = (WIN_Y / 2) + (ray.wall_height / 2);
	if (ray.wall_top_pixel < 0)
		ray.wall_top_pixel = 0;
	if (ray.wall_bottom_pixel > WIN_Y)
		ray.wall_bottom_pixel = WIN_Y;
	return (ray);
}

void	init_frame(t_teximg *img, t_game *game)
{
	img->frames[0] = mlx_xpm_file_to_image(game->mlx,
			"textures/1.xpm", &img->w[0], &img->h[0]);
	if (!img->frames[0])
	{
		ft_putendl_fd(INV_XPM, 2);
		clean_exit(game);
	}
	img->frames[1] = mlx_xpm_file_to_image(game->mlx,
			"textures/2.xpm", &img->w[1], &img->h[1]);
	if (!img->frames[1])
	{
		ft_putendl_fd(INV_XPM, 2);
		clean_exit(game);
	}
	img->current_frame = 0;
	img->frame_counter = 0;
}

void	init_player(t_game *game)
{
	game->screen.img = mlx_new_image(game->mlx, WIN_X, WIN_Y);
	if (!game->screen.img)
		clean_exit(game);
	game->screen.addr = mlx_get_data_addr(game->screen.img,
			&game->screen.bpp, &game->screen.line_len, &game->screen.endian);
	if (!game->screen.addr)
		clean_exit(game);
	game->screen.width = WIN_X;
	game->screen.height = WIN_Y;
	game->player.x = (game->formap.x + 0.5) * TILE_SIZE;
	game->player.y = (game->formap.y + 0.5) * TILE_SIZE;
	game->player.move_dir = 0;
	game->player.turn = 0;
	if (game->formap.dir == 'N')
		game->player.rotate = 270 * (M_PI / 180);
	else if (game->formap.dir == 'S')
		game->player.rotate = 90 * (M_PI / 180);
	else if (game->formap.dir == 'W')
		game->player.rotate = 180 * (M_PI / 180);
	else if (game->formap.dir == 'E')
		game->player.rotate = 0 * (M_PI / 180);
}
