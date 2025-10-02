/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:39:17 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/02 15:39:24 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define MAX_LINES 1000

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;
	char	*all_lines[MAX_LINES];
	int		lines_count;
	t_cub	cub;
	int		map_start_index;
	int		i;

	lines_count = 0;
	map_start_index = -1;
	fd = check_and_open_file(argc, argv);
	if (fd < 0)
		return (1);
	initialize_cub(&cub);
	while ((line = get_next_line(fd)) != NULL)
	{
		if (lines_count >= MAX_LINES)
			error_exit("Too many lines in map file");
		all_lines[lines_count++] = line;
	}
	close(fd);
	all_lines[lines_count] = NULL;
	i = 0;
	while (i < lines_count)
	{
		if (is_empty_line(all_lines[i]))
		{
			i++;
			continue ;
		}
		if (parse_texture(&cub, all_lines[i]))
		{
			printf("Parsed texture: %s", all_lines[i]);
			i++;
			continue ;
		}
		if (is_color(all_lines[i]))
		{
			if (parse_colors(&cub, all_lines[i]))
			{
				printf("Parsed color: %s", all_lines[i]);
				i++;
				continue ;
			}
		}
		if (cub.found_north && cub.found_south && cub.found_east
			&& cub.found_west && cub.found_floor && cub.found_ceiling)
		{
			map_start_index = i;
			break ;
		}
		check_colors_textures(&cub);
	}
	if (map_start_index != -1)
	{
		printf("Parsing map...\n");
		parse_and_validate_map(&cub, all_lines, map_start_index);
	}
	else
		error_exit("No map found in file");
	i = 0;
	while (i < lines_count)
		free(all_lines[i++]);
	free_textures(&cub.tex_north);
	free_textures(&cub.tex_south);
	free_textures(&cub.tex_west);
	free_textures(&cub.tex_east);
	free_map(cub.map);
	printf("success\n");
	return (0);
}
