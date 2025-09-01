/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:28:17 by mohidbel          #+#    #+#             */
/*   Updated: 2025/09/01 15:28:18 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	can_move(t_game *game, double newX, double newY)
{
	int	mapX1;
	int	mapY1;
	int	mapX2;
	int	mapY2;

	mapX1 = (int)((newX - COLLISION_BUFFER) / TILE_SIZE);
	mapY1 = (int)((newY - COLLISION_BUFFER) / TILE_SIZE);
	mapX2 = (int)((newX + COLLISION_BUFFER) / TILE_SIZE);
	mapY2 = (int)((newY + COLLISION_BUFFER) / TILE_SIZE);
	if (mapX1 < 0 || mapY1 < 0 || mapX2 >= game->formap.WID || mapY2 >= game->formap.HEI)
		return (0);
	if (game->formap.map2[mapY1][mapX1] == '1' ||
		game->formap.map2[mapY1][mapX2] == '1' ||
		game->formap.map2[mapY2][mapX1] == '1' ||
		game->formap.map2[mapY2][mapX2] == '1')
		return (0);
	return (1);
}

void update_player_pos(t_game *game)
{
	double	new_x;
	double	new_y;

	new_x = game->player.x;
	new_y = game->player.y;
	if (game->player.move_side != 0)
	{
		new_x += cos(game->player.rotate + (M_PI / 2)) * move_speed * game->player.move_side;
		new_y += sin(game->player.rotate + (M_PI / 2)) * move_speed * game->player.move_side;
	}
	else if (game->player.move_dir != 0)
	{
		new_x += cos(game->player.rotate) * move_speed * game->player.move_dir;
		new_y += sin(game->player.rotate) * move_speed * game->player.move_dir;	
	}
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
		game->player.rotate += rotate_speed * game->player.turn;
	if (game->player.rotate > 2 * M_PI)
		game->player.rotate = fmod(game->player.rotate, 2 * M_PI);
	else if (game->player.rotate < 0)
		game->player.rotate += 2 * M_PI;
}