/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 16:33:13 by memahamo          #+#    #+#             */
/*   Updated: 2025/10/07 00:15:03 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

double	y_textures(t_map *map, int *y)
{
	double	step;
	double	tex_pos;
	int		texture_y;

	step = 64.0 / map->d3D->h_line;
	if (map->d3D->h_line > map->d3D->sc_h)
		tex_pos = ((*y) + (map->d3D->h_line - map->d3D->sc_h) / 2.0) * step;
	else
		tex_pos = ((*y) - map->d3D->start_w) * step;
	texture_y = (int)tex_pos & 63;//tex_pos % 64 
	return (texture_y);
}

int	select_color(t_map *map, double angle, int *y)
{
	int	tx_x;
	int	tx_y;

	tx_y = y_textures(map, y);
	if (map->ray->is_door) //part bonus
	   return (get_door_color(map, tx_y));
	if (map->ray->c == 'h')
	{
		tx_x = (int)map->ray->x % 64;
		if (!is_down(angle))
			return (*(unsigned int *)(map->n->add + (tx_y * map->n->len_line)
				+ (tx_x * (map->n->bpp / 8))));
		else
			return (*(unsigned int *)(map->s->add + (tx_y * map->s->len_line)
				+ (tx_x * (map->s->bpp / 8))));
	}
	else
	{
		tx_x = (int)map->ray->y % 64;
		if (!is_left(angle))
			return (*(unsigned int *)(map->e->add + (tx_y * map->e->len_line)
				+ (tx_x * (map->e->bpp / 8))));
		else
			return (*(unsigned int *)(map->w->add + (tx_y * map->w->len_line)
				+ (tx_x * (map->w->bpp / 8))));
	}
}

void	draw_wall(t_map *map, int *y, int x, double tmp_angle)
{
	int	offset;
	int	color;

	while ((*y) < map->d3D->end_w)
	{
		color = select_color(map, tmp_angle, y);
		offset = ((*y) * map->len_line) + (x * (map->bpp / 8));
		*(unsigned int *)(map->addr + offset) = color;
		(*y)++;
	}
}

void	draw_sky(t_map *map, int *y, int x)
{
	int	offset;

	while ((*y) < map->d3D->start_w)
	{
		offset = ((*y) * map->len_line) + (x * (map->bpp / 8));
		*(unsigned int *)(map->addr + offset) = map->s_color;
		(*y)++;
	}
}

void	draw_floor(t_map *map, int *y, int x)
{
	int	offset;

	while ((*y) < map->d3D->sc_h)
	{
		offset = ((*y) * map->len_line) + (x * (map->bpp / 8));
		*(unsigned int *)(map->addr + offset) = map->f_color;
		(*y)++;
	}
}
