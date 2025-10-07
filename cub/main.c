/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:39:17 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/07 01:26:24 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
//new main

#define INITIAL_SIZE 100 
#define GROW_SIZE 50  

void	final_map(t_map *map, t_cub *cup)
{
	int i;

	i = 0;
	map->f_color = rgb_to_int(cup->floor_r, cup->floor_g, cup->floor_b);
	map->s_color = rgb_to_int(cup->ceiling_r, cup->ceiling_g, cup->ceiling_b);
	map->map2d = malloc(sizeof(char *) * (cup->map_height + 1));
	while (i < cup->map_height)
	{
		map->map2d[i] = calloc(sizeof(char), cup->map_width);
		ft_strlcat(map->map2d[i], cup->map[i], cup->map_width);
		i++;
	}
	map->map2d[i] = NULL;
}

char	**read_all_lines(int fd, int *lines_count)
{
	char	**lines;
	char	*line;
	int		capacity;
	int		count;
	char	**tmp;

	capacity = INITIAL_SIZE;
	count = 0;
	lines = malloc(sizeof(char *) * capacity);
	if (!lines)
		return (NULL);
	while ((line = get_next_line(fd)) != NULL)
	{
		if (count >= capacity - 1)
		{
			capacity += GROW_SIZE;
			tmp = realloc(lines, sizeof(char *) * capacity);
			if (!tmp)
			{
				while (count > 0)
					free(lines[--count]);
				free(lines);
				free(line);
				return (NULL);
			}
			lines = tmp;
		}
		lines[count++] = line;
	}
	lines[count] = NULL;
	*lines_count = count;
	return (lines);
}

int	main(int argc, char **argv)
{
	t_map	*map;
	int		fd;
	char	**all_lines;
	int		lines_count;
	t_cub	cub;
	int		map_start_index;
	int		i;

	fd = check_and_open_file(argc, argv);
	if (fd < 0)
		return (1);
	all_lines = read_all_lines(fd, &lines_count);
	close(fd);
	if (!all_lines)
		error_exit("Failed to read file");
	if (lines_count == 0)
	{
		free(all_lines);
		error_exit("Empty file");
	}
	initialize_cub(&cub);
	map_start_index = -1;
	i = 0;
	
	while (i < lines_count)
	{
		if (is_empty_line(all_lines[i]))
		{
			i++;
			continue;
		}
		if (parse_texture(&cub, all_lines[i]))
		{
			i++;
			continue;
		}
		if (is_color(all_lines[i]))
		{
			if (parse_colors(&cub, all_lines[i]))
			{
				i++;
				continue;
			}
		}
		if (cub.found_north && cub.found_south && cub.found_east
			&& cub.found_west && cub.found_floor && cub.found_ceiling && cub.found_door)
		{
			map_start_index = i;
			break;
		}
		check_colors_textures(&cub);
	}
	if (map_start_index != -1)
		parse_and_validate_map(&cub, all_lines, map_start_index);
	else
		error_exit("No map found in file");
	map = malloc(sizeof(t_map));
	final_map(map, &cub);
	start_game(map, &cub);
	i = 0;
	while (i < lines_count)
		free(all_lines[i++]);
	free(all_lines);
	free_textures(&cub.tex_north);
	free_textures(&cub.tex_south);
	free_textures(&cub.tex_west);
	free_textures(&cub.tex_east);
	free_map(cub.map);
	return (0);
}
