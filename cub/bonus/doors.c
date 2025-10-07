#include "../cub3d.h"
//part bonus
void	toggle_door(t_map *map)
{
	int	door_x;
	int	door_y;
	double	check_x;
	double	check_y;

	check_x = map->player->x_r + cos(map->player->angle) * TILE * 1.5;
	check_y = map->player->y_r + sin(map->player->angle) * TILE * 1.5;
	if (!inside_map(map, check_x, check_y))
		return ;
	door_x = (int)(check_x / TILE);
	door_y = (int)(check_y / TILE);
	if (map->map2d[door_y][door_x] == 'D')
		map->map2d[door_y][door_x] = '0';
	else if (map->map2d[door_y][door_x] == '0')
		map->map2d[door_y][door_x] = 'D';
}
int	get_door_color(t_map *map, int tx_y)
{
	int	tx_x;
	
	if (map->ray->c == 'h')
		tx_x = (int)map->ray->x % 64;
	else
		tx_x = (int)map->ray->y % 64;
	
	return (*(unsigned int *)(map->door_tex->add + (tx_y * map->door_tex->len_line)
		+ (tx_x * (map->door_tex->bpp / 8))));
}
