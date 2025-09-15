/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:28:22 by mohidbel          #+#    #+#             */
/*   Updated: 2025/09/15 11:11:00 by mohidbel         ###   ########.fr       */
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
