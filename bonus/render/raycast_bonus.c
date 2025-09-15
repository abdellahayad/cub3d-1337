/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:28:08 by mohidbel          #+#    #+#             */
/*   Updated: 2025/09/15 11:06:24 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

double	normalize_angle(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle += 2 * M_PI;
	return (angle);
}

void	raycasting(t_game *game)
{
	double	ray_angle;
	t_ray	ray;
	int		x;

	x = 0;
	ray_angle = game->player.rotate - ((FOV_ANGLE * (M_PI / 180)) / 2);
	while (x < WIN_X)
	{
		ray = init_ray(game, ray_angle);
		draw_wall_slice(game, x, &ray);
		ray_angle += (FOV_ANGLE * (M_PI / 180)) / WIN_X;
		ray_angle = normalize_angle(ray_angle);
		x++;
	}
}

void	print_control(t_game *game)
{
	mlx_string_put(game->mlx, game->win, WIN_X - 220,
		WIN_Y - (WIN_Y - 10), 0x000000, "== CUB3D CONTROLS ==");
	mlx_string_put(game->mlx, game->win, WIN_X - 200,
		WIN_Y - (WIN_Y - 30), 0x000000, "W: MOVE FORWARD");
	mlx_string_put(game->mlx, game->win, WIN_X - 200,
		WIN_Y - (WIN_Y - 50), 0x000000, "S: MOVE BACKWARD");
	mlx_string_put(game->mlx, game->win, WIN_X - 200,
		WIN_Y - (WIN_Y - 70), 0x000000, "A: MOVE LEFT");
	mlx_string_put(game->mlx, game->win, WIN_X - 200,
		WIN_Y - (WIN_Y - 90), 0x000000, "D: MOVE RIGHT");
	mlx_string_put(game->mlx, game->win, WIN_X - 200,
		WIN_Y - (WIN_Y - 110), 0x000000, ">: ROTATE RIGHT");
	mlx_string_put(game->mlx, game->win, WIN_X - 200,
		WIN_Y - (WIN_Y - 130), 0x000000, "<: ROTATE LEFT");
}

int	game_loop(t_game *game)
{
	update_player_pos(game);
	raycasting(game);
	game->teximg.frame_counter++;
	if (game->teximg.frame_counter >= 15)
	{
		game->teximg.current_frame = (game->teximg.current_frame + 1) % 2;
		game->teximg.frame_counter = 0;
	}
	mlx_clear_window(game->mlx, game->win);
	mlx_put_image_to_window(game->mlx, game->win,
		game->screen.img, 0, 0);
	mlx_put_image_to_window(game->mlx, game->win,
		game->teximg.frames[game->teximg.current_frame],
		(WIN_X - game->teximg.w[game->teximg.current_frame]) / 2,
		WIN_Y - game->teximg.h[game->teximg.current_frame]);
	print_control(game);
	return (0);
}
