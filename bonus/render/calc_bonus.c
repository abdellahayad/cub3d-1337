/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:28:36 by mohidbel          #+#    #+#             */
/*   Updated: 2025/09/15 11:05:57 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

int	has_wall_at(t_game *game, double x, double y)
{
	int	map_x;
	int	map_y;

	if (x < 0 || y < 0 || x >= game->formap.wid * TILE_SIZE
		|| y >= game->formap.hei * TILE_SIZE)
		return (1);
	map_x = (int)(x / TILE_SIZE);
	map_y = (int)(y / TILE_SIZE);
	return (game->formap.map2[map_y][map_x] == '1');
}

static double	get_horiz_hit(t_game *game, double ax, double ay, t_ray *ray)
{
	int	flag;

	if (ray->is_up)
		flag = 1;
	else
		flag = 0;
	while (ax >= 0 && ay >= 0
		&& ax < game->formap.wid * TILE_SIZE
		&& ay < game->formap.hei * TILE_SIZE)
	{
		if (has_wall_at(game, ax, ay - flag))
		{
			ray->hit_x = ax;
			ray->hit_y = ay;
			ray->dist = sqrt(pow(ax - game->player.x, 2)
					+ pow(ay - game->player.y, 2));
			return (ray->dist);
		}
		ax += ray->step_x;
		ay += ray->step_y;
	}
	return (INFINITY);
}

double	horizontal(t_game *game, double ray_angle, t_ray *ray)
{
	double	ax;
	double	ay;

	ray->hit_vertical = 0;
	ay = floor(game->player.y / TILE_SIZE) * TILE_SIZE;
	if (ray->is_down)
		ay += TILE_SIZE;
	ax = game->player.x + (ay - game->player.y) / tan(ray_angle);
	if (ray->is_up)
		ray->step_y = -TILE_SIZE;
	else
		ray->step_y = TILE_SIZE;
	ray->step_x = ray->step_y / tan(ray_angle);
	if (ray->is_left && ray->step_x > 0)
		ray->step_x *= -1;
	if (ray->is_right && ray->step_x < 0)
		ray->step_x *= -1;
	return (get_horiz_hit(game, ax, ay, ray));
}

static double	get_vertical_hit(t_game *game, double ax, double ay, t_ray *ray)
{
	int	flag;

	if (ray->is_left)
		flag = 1;
	else
		flag = 0;
	while (ax >= 0 && ay >= 0
		&& ax < game->formap.wid * TILE_SIZE
		&& ay < game->formap.hei * TILE_SIZE)
	{
		if (has_wall_at(game, ax - flag, ay))
		{
			ray->hit_x = ax;
			ray->hit_y = ay;
			ray->dist = sqrt(pow(ax - game->player.x, 2)
					+ pow(ay - game->player.y, 2));
			return (ray->dist);
		}
		ax += ray->step_x;
		ay += ray->step_y;
	}
	return (INFINITY);
}

double	vertical(t_game *game, double ray_angle, t_ray *ray)
{
	double	ax;
	double	ay;

	ray->hit_vertical = 1;
	ax = floor(game->player.x / TILE_SIZE) * TILE_SIZE;
	if (ray->is_right)
		ax += TILE_SIZE;
	ay = tan(ray_angle) * (ax - game->player.x) + game->player.y;
	ray->step_x = TILE_SIZE;
	if (ray->is_left)
		ray->step_x *= -1;
	ray->step_y = ray->step_x * tan(ray_angle);
	if ((ray->is_up && ray->step_y > 0) || (ray->is_down && ray->step_y < 0))
		ray->step_y *= -1;
	return (get_vertical_hit(game, ax, ay, ray));
}
