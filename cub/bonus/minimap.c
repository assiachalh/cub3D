#include "../cub3d.h"
// part bonus
#define MINI_TILE 8
#define MINI_OFFSET 10
#define MINI_BORDER 1

static void	put_pixel(t_map *map, int x, int y, int color)
{
	int	offset;

	if (x >= 0 && y >= 0 && x < map->d3D->sc_w && y < map->d3D->sc_h)
	{
		offset = (y * map->len_line) + (x * (map->bpp / 8));
		*(unsigned int *)(map->addr + offset) = color;
	}
}

static void	draw_square(t_map *map, int x, int y, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < MINI_TILE)
	{
		j = 0;
		while (j < MINI_TILE)
		{
			if (i == 0 || j == 0 || i == MINI_TILE - 1 || j == MINI_TILE - 1)
				put_pixel(map, x + j, y + i, 0x000000);
			else
				put_pixel(map, x + j, y + i, color);
			j++;
		}
		i++;
	}
}

static void	draw_player(t_map *map, int x, int y)
{
	int	i;
	int	j;

	i = -1;
	while (i <= 1)
	{
		j = -1;
		while (j <= 1)
		{
			put_pixel(map, x + j, y + i, 0xFF0000);
			j++;
		}
		i++;
	}
	i = 0;
	while (i < 10)
	{
		put_pixel(map, x + (int)(cos(map->player->angle) * i), y
			+ (int)(sin(map->player->angle) * i), 0xFFFF00);
		i++;
	}
}

static int	get_tile_color(char c)
{
	if (c == '1')
		return (0x202020);
	else if (c == '0')
		return (0xE0E0E0);
	else if (c == 'D')
		return (0xA0522D);
	else if (c == 'O')
		return (0xDEB887);
	return (0x66CC66);
}

void	draw_minimap(t_map *map)
{
	int	y;
	int	x;
	int	px;
	int	py;

	if (!map || !map->map2d || !map->player)
		return ;
	y = 0;
	while (map->map2d[y])
	{
		x = 0;
		while (map->map2d[y][x])
		{
			draw_square(map, MINI_OFFSET + (x * MINI_TILE), MINI_OFFSET + (y
					* MINI_TILE), get_tile_color(map->map2d[y][x]));
			x++;
		}
		y++;
	}
	px = MINI_OFFSET + ((int)(map->player->x_r / TILE) * MINI_TILE) + MINI_TILE
		/ 2;
	py = MINI_OFFSET + ((int)(map->player->y_r / TILE) * MINI_TILE) + MINI_TILE
		/ 2;
	draw_player(map, px, py);
}
