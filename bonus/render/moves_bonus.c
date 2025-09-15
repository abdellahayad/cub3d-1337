/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:28:17 by mohidbel          #+#    #+#             */
/*   Updated: 2025/09/15 11:06:20 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

static int	can_move(t_game *game, double newX, double newY)
{
	int	mapx1;
	int	mapy1;
	int	mapx2;
	int	mapy2;

	mapx1 = (int)((newX - COLLISION_BUFFER) / TILE_SIZE);
	mapy1 = (int)((newY - COLLISION_BUFFER) / TILE_SIZE);
	mapx2 = (int)((newX + COLLISION_BUFFER) / TILE_SIZE);
	mapy2 = (int)((newY + COLLISION_BUFFER) / TILE_SIZE);
	if (mapx1 < 0 || mapy1 < 0 || mapx2 >= game->formap.wid
		|| mapy2 >= game->formap.hei)
		return (0);
	if (game->formap.map2[mapy1][mapx1] == '1' ||
		game->formap.map2[mapy1][mapx2] == '1' ||
		game->formap.map2[mapy2][mapx1] == '1' ||
		game->formap.map2[mapy2][mapx2] == '1')
		return (0);
	return (1);
}

static void	move_and_rotate(t_game *game, double new_x, double new_y)
{
	if (can_move(game, new_x, new_y))
	{
		game->player.x = new_x;
		game->player.y = new_y;
	}
	else if (can_move(game, new_x, game->player.y))
		game->player.x = new_x;
	else if (can_move(game, game->player.x, new_y))
		game->player.y = new_y;
	if (game->player.turn != 0)
		game->player.rotate += ROTATE_SPEED * game->player.turn;
	if (game->player.rotate > 2 * M_PI)
		game->player.rotate = fmod(game->player.rotate, 2 * M_PI);
	else if (game->player.rotate < 0)
		game->player.rotate += 2 * M_PI;
}

void	update_player_pos(t_game *game)
{
	double	new_x;
	double	new_y;

	new_x = game->player.x;
	new_y = game->player.y;
	if (game->player.move_side != 0)
	{
		new_x += cos(game->player.rotate + (M_PI / 2))
			* MOVE_SPEED * game->player.move_side;
		new_y += sin(game->player.rotate + (M_PI / 2))
			* MOVE_SPEED * game->player.move_side;
	}
	else if (game->player.move_dir != 0)
	{
		new_x += cos(game->player.rotate)
			* MOVE_SPEED * game->player.move_dir;
		new_y += sin(game->player.rotate)
			* MOVE_SPEED * game->player.move_dir;
	}
	move_and_rotate(game, new_x, new_y);
}

int	keypress(int keycode, t_game *game)
{
	if (keycode == 53)
	{
		clean_exit(game);
		exit (0);
	}
	else if (keycode == 13)
		game->player.move_dir = 1;
	else if (keycode == 1)
		game->player.move_dir = -1;
	else if (keycode == 123)
		game->player.turn = -1;
	else if (keycode == 124)
		game->player.turn = 1;
	else if (keycode == 2)
		game->player.move_side = 1;
	else if (keycode == 0)
		game->player.move_side = -1;
	return (0);
}

int	key_release(int keycode, t_game *game)
{
	if (keycode == 126 || keycode == 125 || keycode == 13 || keycode == 1)
		game->player.move_dir = 0;
	else if (keycode == 123 || keycode == 124)
		game->player.turn = 0;
	else if (keycode == 2 || keycode == 0)
		game->player.move_side = 0;
	return (0);
}
