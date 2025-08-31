/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:35:42 by aayad             #+#    #+#             */
/*   Updated: 2025/08/31 09:35:59 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void draw_wall_slice(t_game *game, int x, double ray_angle, t_ray *ray)
{
	int tex_id;

	if (ray->hit_vertical) 
	{
		if (ray->is_right)
			tex_id = 3; // WE texture
		else
			tex_id = 2; // EA texture
	} 
	else 
	{
		if (ray->is_down)
			tex_id = 0; // NO texture
		else
			tex_id = 1; // SO texture
	}

    int *texture = game->fortex.texture[tex_id];
    int tex_width = game->fortex.width[tex_id];
	int tex_height = game->fortex.height[tex_id];

    double tex_x;
	if (ray->hit_vertical)
	{
		double hit_pos = fmod(ray->hit_y * (tex_width / TILE_SIZE), tex_width);
		tex_x = hit_pos;
	}
	else 
	{
		double hit_pos = fmod(ray->hit_x * (tex_width / TILE_SIZE), tex_width);
		tex_x = hit_pos;
	}

	if (tex_x < 0) tex_x = 0;
    double step = (double)tex_height / ray->wall_height;
    double tex_y = (ray->wall_top_pixel - (WIN_Y / 2.0) + (ray->wall_height / 2)) * step;
	if (tex_y < 0)
		tex_y = 0;
	int y = 0;
    while ( y < WIN_Y)
    {
        if (y < ray->wall_top_pixel)
        {
            my_mlx_pixel_put(game, x, y, 0x91F3ED); // ceiling
        }
        else if (y <= ray->wall_bottom_pixel)
        {
            int tex_index = (int)(floor(tex_y) * tex_width + tex_x);
            int color = texture[tex_index];
            my_mlx_pixel_put(game, x, y, color);
            tex_y += step;
        }
        else
        {
            my_mlx_pixel_put(game, x, y, 0x8A9A5B); // floor
        }
		y++;
    }
}
