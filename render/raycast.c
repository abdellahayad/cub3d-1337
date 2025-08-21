#include "../cub3d.h"

int can_move(t_game *game, double newX, double newY)
{
	int mapX1 = (int)((newX - COLLISION_BUFFER) / TILE_SIZE);
	int mapY1 = (int)((newY - COLLISION_BUFFER) / TILE_SIZE);
	int mapX2 = (int)((newX + COLLISION_BUFFER) / TILE_SIZE);
	int mapY2 = (int)((newY + COLLISION_BUFFER) / TILE_SIZE);

	if (mapX1 < 0 || mapY1 < 0 || mapX2 >= game->formap.WID || mapY2 >= game->formap.HEI)
		return 0;

	if (game->formap.map[mapY1][mapX1] == '1' ||
		game->formap.map[mapY1][mapX2] == '1' ||
		game->formap.map[mapY2][mapX1] == '1' ||
		game->formap.map[mapY2][mapX2] == '1')
		return 0;

	return 1;
}

void update_player_pos(t_game *game)
{
	double new_x = game->player.x;
	double new_y = game->player.y;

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

double normalize_angle(double angle)
{
    angle = fmod(angle, 2 * M_PI);
    if (angle < 0)
        angle += 2 * M_PI;
    return angle;
}

int has_wall_at(t_game *game, double x, double y)
{
    if (x < 0 || y < 0 || x >= game->formap.WID * TILE_SIZE || y >= game->formap.HEI * TILE_SIZE)
		return 1;
    int map_x = (int)(x / TILE_SIZE);
    int map_y = (int)(y / TILE_SIZE);
    return (game->formap.map[map_y][map_x] == '1');
}

double dist_between_two(double ax, double ay, double px, double py)
{
	return (sqrt(pow(ax - px, 2) + pow(ay - py, 2)));
}

double horizontal(t_game *game, double ray_angle)
{
	int is_down = ray_angle > 0 && ray_angle < M_PI;
	int is_up = !is_down;
	int is_right = ray_angle < (0.5 * M_PI) || ray_angle > (1.5 * M_PI);
	int is_left = !is_right;
	int flag;

	double ay = floor(game->player.y / TILE_SIZE) * TILE_SIZE;;
	if (is_down)
		ay += TILE_SIZE;
	double ax = game->player.x + (ay - game->player.y) / tan(ray_angle);
	double ay_step = TILE_SIZE;
	if (is_up)
		ay_step *= -1;
	double ax_step = ay_step / tan(ray_angle);
	if (is_left && ax_step > 0)
		ax_step *= -1;
	if (is_right && ax_step < 0)
		ax_step *= -1;
	while (ax >= 0 && ay >= 0 && ax < game->formap.WID * TILE_SIZE && ay < game->formap.HEI * TILE_SIZE)
	{
		if (is_up)
			flag = 1;
		else 
			flag = 0;
		if (has_wall_at(game, ax, ay - flag))
			return (dist_between_two(ax, ay, game->player.x, game->player.y));
		ax += ax_step;
    	ay += ay_step;
	}
	return (INFINITY);
}

double vertical(t_game *game, double ray_angle)
{
	int is_down = ray_angle > 0 && ray_angle < M_PI;
	int is_up = !is_down;
	int is_right = ray_angle < (0.5 * M_PI) || ray_angle > (1.5 * M_PI);
	int is_left = !is_right;
	int flag;

	double ax = floor(game->player.x / TILE_SIZE) * TILE_SIZE;;
	if (is_right)
		ax += TILE_SIZE;
	double ay = (tan(ray_angle) * (ax - game->player.x)) + game->player.y;
	double ax_step = TILE_SIZE;
	double ay_step = ax_step * tan(ray_angle);
	if (is_left)
		ax_step *= -1;
	if (is_up && ay_step > 0)
		ay_step *= -1;
	if (is_down && ay_step < 0)
		ay_step *= -1;
	while (ax >= 0 && ay >= 0 && ax < game->formap.WID * TILE_SIZE && ay < game->formap.HEI * TILE_SIZE)
	{
		if (is_left)
			flag = 1;
		else 
			flag = 0;
		if (has_wall_at(game, ax - flag, ay))
			return (dist_between_two(ax, ay, game->player.x, game->player.y));
		ax += ax_step;
    	ay += ay_step;
	}
	return (INFINITY);
}

void draw_wall_slice(t_game *game, int x, double distance, double ray_angle)
{
    double corrected_dist;
    double wall_height;
    int wall_top_pixel;
    int wall_bottom_pixel;
    double distance_proj_plane = (WIN_X / 2) / tan(FOV_ANGLE / 2);

    // Correct fish-eye distortion
    corrected_dist = distance * cos(ray_angle - game->player.rotate);

    // Calculate wall height on screen
    wall_height = (TILE_SIZE / corrected_dist) * distance_proj_plane;

    // Calculate start and end y pixels to draw vertical slice
    wall_top_pixel = (WIN_Y / 2) - (wall_height / 2);
    wall_bottom_pixel = (WIN_Y / 2) + (wall_height / 2);

    // Clamp to screen limits
    if (wall_top_pixel < 0)
        wall_top_pixel = 0;
	if (wall_bottom_pixel > WIN_Y)
   		wall_bottom_pixel = WIN_Y;

    for (int y = 0; y < WIN_Y; y++)
    {
        if (y < wall_top_pixel)
            my_mlx_pixel_put(game, x, y, 0x91F3ED);   // Ceiling color
        else if (y <= wall_bottom_pixel)
            my_mlx_pixel_put(game, x, y, 0x696969);   // Wall color (white for now)
        else
            my_mlx_pixel_put(game, x, y, 0x034D17);   // Floor color
    }
	
}

void raycasting(t_game *game)
{
	double ray_angle;
	double dist_horizontal;
	double dist_vertical;
	double dist;

	ray_angle = game->player.rotate - (FOV_ANGLE / 2);
    for (int x = 0; x < WIN_X; x++)
    {
		// horizonta
		dist_horizontal = horizontal(game, ray_angle);

		// vertical
		dist_vertical = vertical(game, ray_angle);

		if (dist_horizontal < dist_vertical)
			dist = dist_horizontal;
		else
			dist = dist_vertical;

		// rendering the wall
		draw_wall_slice(game, x, dist, ray_angle);

		// add steps in ray angle
		ray_angle += FOV_ANGLE / WIN_X;
		ray_angle = normalize_angle(ray_angle);
    }
}

int game_loop(t_game *game)
{
	update_player_pos(game);
	raycasting(game);
	draw_minimap(game);
	mlx_put_image_to_window(game->mlx, game->win, game->teximg.img, 0, 0);
	return (0);
}

