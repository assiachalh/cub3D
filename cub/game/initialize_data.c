/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize_data.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:41:21 by memahamo          #+#    #+#             */
/*   Updated: 2025/10/07 01:02:32 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	select_angle_postion(t_map *map, char c)
{
	if (c == 'N')
		map->player->angle = (3 * M_PI) / 2;
	else if (c == 'S')
		map->player->angle = M_PI / 2;
	else if (c == 'E')
		map->player->angle = 0;
	else if (c == 'W')
		map->player->angle = M_PI;
	map->player->y -= 1;
	map->player->x_r = (map->player->x * TILE) + (TILE / 2);
	map->player->y_r = (map->player->y * TILE) + (TILE / 2);
}

void	initialize_pdata(t_map *map)
{
	int		j;
	char	c;

	j = 0;
	map->player->y = 0;
	while (map->map2d[map->player->y] && j == 0)
	{
		map->player->x = 0;
		while (map->map2d[map->player->y][map->player->x] && j == 0)
		{
			if (map->map2d[map->player->y][map->player->x] == 'N'
				|| map->map2d[map->player->y][map->player->x] == 'S'
				|| map->map2d[map->player->y][map->player->x] == 'E'
				|| map->map2d[map->player->y][map->player->x] == 'W')
			{
				c = map->map2d[map->player->y][map->player->x];
				map->map2d[map->player->y][map->player->x] = 'P';
				j = 1;
				continue ;
			}
			map->player->x++;
		}
		map->player->y++;
	}
	select_angle_postion(map, c);
}

void	w_h(t_map *map)
{
	int	j;
	int	i;
	int	max;

	j = 0;
	i = 0;
	max = 0;
	while (map->map2d[j])
	{
		i = 0;
		while (map->map2d[j][i])
			i++;
		if (max < i)
			max = i;
		j++;
	}
	map->player->w = max;
	map->player->h = j;
}

void	initialize_data_structs(t_map *map, t_cub *cub)
{
	map->player = malloc(sizeof(t_pinfo));
	map->d3D = malloc(sizeof(t_game));
	map->key = malloc(sizeof(t_keys));
	map->n = malloc(sizeof(t_textures));
	map->e = malloc(sizeof(t_textures));
	map->w = malloc(sizeof(t_textures));
	map->s = malloc(sizeof(t_textures));
	map->door_tex = malloc(sizeof(t_textures)); //part bonus
	initialize_pdata(map);
	w_h(map);
	map->d3D->sc_w = 1920;
	map->d3D->sc_h = 1080;
	map->d3D->fov = M_PI / 3;
	map->d3D->distance_plan = (map->d3D->sc_w / 2) / tan(map->d3D->fov / 2);
	map->d3D->const_op = map->d3D->distance_plan * TILE;
	map->key->n_x = map->player->x_r;
	map->key->n_y = map->player->y_r;
	map->n->path = ft_strdup(cub->tex_north);
	map->s->path = ft_strdup(cub->tex_south);
	map->e->path = ft_strdup(cub->tex_east);
	map->w->path = ft_strdup(cub->tex_west);
	map->door_tex->path = ft_strdup(cub->tex_door); //bonus
}


