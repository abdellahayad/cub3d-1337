/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 09:35:42 by aayad             #+#    #+#             */
/*   Updated: 2025/09/03 09:33:41 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int	get_tex_id(t_ray *ray)
{
	if (ray->hit_vertical)
	{
		if (ray->is_right)
			return (3);
		else
			return (2);
	}
	else
	{
		if (ray->is_down)
			return (0);
		else
			return (1);
	}
}

static double	get_tex_x(t_ray *ray, int tex_width)
{
	double	hit_pos;

	if (ray->hit_vertical)
		hit_pos = fmod(ray->hit_y * (tex_width / TILE_SIZE), tex_width);
	else
		hit_pos = fmod(ray->hit_x * (tex_width / TILE_SIZE), tex_width);
	if (hit_pos < 0)
		return (0);
	return (hit_pos);
}

static void	draw_pixel_line(t_game *game, t_ray *ray, int x,
				t_texinfo tex)
{
	int	y;
	int	color;

	y = -1;
	while (++y < WIN_Y)
	{
		if (y < ray->wall_top_pixel)
			my_mlx_pixel_put(game, x, y, 0x91F3ED);
		else if (y <= ray->wall_bottom_pixel)
		{
			color = tex.texture[(int)(floor(tex.tex_y)
					* tex.width + tex.tex_x)];
			my_mlx_pixel_put(game, x, y, color);
			tex.tex_y += tex.step;
		}
		else
			my_mlx_pixel_put(game, x, y, 0x8A9A5B);
	}
}

void	draw_wall_slice(t_game *game, int x, t_ray *ray)
{
	t_texinfo	tex;

	tex.id = get_tex_id(ray);
	tex.texture = game->fortex.texture[tex.id];
	tex.width = game->fortex.width[tex.id];
	tex.height = game->fortex.height[tex.id];
	tex.tex_x = get_tex_x(ray, tex.width);
	tex.step = (double)tex.height / ray->wall_height;
	tex.tex_y = (ray->wall_top_pixel - (WIN_Y / 2.0)
			+ (ray->wall_height / 2)) * tex.step;
	if (tex.tex_y < 0)
		tex.tex_y = 0;
	draw_pixel_line(game, ray, x, tex);
}
