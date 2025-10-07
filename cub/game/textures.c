/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/01 14:24:51 by memahamo          #+#    #+#             */
/*   Updated: 2025/10/07 00:20:47 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	load_images(t_map *map)
{
	map->e->img = mlx_xpm_file_to_image(map->mlx, map->e->path,
			&map->e->w, &map->e->h);
	map->w->img = mlx_xpm_file_to_image(map->mlx, map->w->path,
			&map->w->w, &map->w->h);
	map->n->img = mlx_xpm_file_to_image(map->mlx, map->n->path,
			&map->n->w, &map->n->h);
	map->s->img = mlx_xpm_file_to_image(map->mlx, map->s->path,
			&map->s->w, &map->s->h);
	map->w->add = mlx_get_data_addr(map->w->img, &map->w->bpp,
			&map->w->len_line, &map->w->endian);
	map->n->add = mlx_get_data_addr(map->n->img, &map->n->bpp,
			&map->n->len_line, &map->n->endian);
	map->s->add = mlx_get_data_addr(map->s->img, &map->s->bpp,
			&map->s->len_line, &map->s->endian);
	map->e->add = mlx_get_data_addr(map->e->img, &map->e->bpp,
			&map->e->len_line, &map->e->endian);
			//part bonus
	map->door_tex->img = mlx_xpm_file_to_image(map->mlx, map->door_tex->path,
			&map->door_tex->w, &map->door_tex->h);
	map->door_tex->add = mlx_get_data_addr(map->door_tex->img, 
			&map->door_tex->bpp, &map->door_tex->len_line, &map->door_tex->endian);
}
