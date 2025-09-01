/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:28:36 by mohidbel          #+#    #+#             */
/*   Updated: 2025/09/01 15:30:23 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	has_wall_at(t_game *game, double x, double y)
{
	int	map_x;
	int	map_y;

	if (x < 0 || y < 0 || x >= game->formap.WID * TILE_SIZE
		|| y >= game->formap.HEI * TILE_SIZE)
		return (1);
	map_x = (int)(x / TILE_SIZE);
	map_y = (int)(y / TILE_SIZE);
	return (game->formap.map2[map_y][map_x] == '1');
}

double	dist_between_two(double ax, double ay, double px, double py)
{
	return (sqrt(pow(ax - px, 2) + pow(ay - py, 2)));
}

double	horizontal(t_game *game, double ray_angle, t_ray *ray)
{
	double	ax;
	double	ay;
	double	ax_step;
	double	ay_step;
	int		flag;

	ray->hit_vertical = 0;
	ay = floor(game->player.y / TILE_SIZE) * TILE_SIZE;;
	if (ray->is_down)
		ay += TILE_SIZE;
	ax = game->player.x + (ay - game->player.y) / tan(ray_angle);
	ay_step = TILE_SIZE;
	if (ray->is_up)
		ay_step *= -1;
	ax_step = ay_step / tan(ray_angle);
	if (ray->is_left && ax_step > 0)
		ax_step *= -1;
	if (ray->is_right && ax_step < 0)
		ax_step *= -1;
	while (ax >= 0 && ay >= 0 && ax < game->formap.WID * TILE_SIZE && ay < game->formap.HEI * TILE_SIZE)
	{
		if (ray->is_up)
			flag = 1;
		else 
			flag = 0;
		if (has_wall_at(game, ax, ay - flag))
		{
			ray->hit_x = ax;
			ray->hit_y = ay;
			ray->distance = dist_between_two(ax, ay, game->player.x, game->player.y);
			return (ray->distance);
		}
		ax += ax_step;
		ay += ay_step;
	}
	return (INFINITY);
}

double	vertical(t_game *game, double ray_angle, t_ray *ray)
{
	double	ax;
	double	ay;
	double	ax_step;
	double	ay_step;
	int		flag;

	ray->hit_vertical = 1;
	ax = floor(game->player.x / TILE_SIZE) * TILE_SIZE;;
	if (ray->is_right)
		ax += TILE_SIZE;
	ay = (tan(ray_angle) * (ax - game->player.x)) + game->player.y;
	ax_step = TILE_SIZE;
	ay_step = ax_step * tan(ray_angle);
	if (ray->is_left)
		ax_step *= -1;
	if (ray->is_up && ay_step > 0)
		ay_step *= -1;
	if (ray->is_down && ay_step < 0)
		ay_step *= -1;
	while (ax >= 0 && ay >= 0 && ax < game->formap.WID * TILE_SIZE && ay < game->formap.HEI * TILE_SIZE)
	{
		if (ray->is_left)
			flag = 1;
		else 
			flag = 0;
		if (has_wall_at(game, ax - flag, ay))
		{
			ray->hit_x = ax;
			ray->hit_y = ay;
			ray->distance = dist_between_two(ax, ay, game->player.x, game->player.y);
			return (ray->distance);
		}
		ax += ax_step;
		ay += ay_step;
	}
	return (INFINITY);
}