/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:21:12 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/02 15:11:42 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int	count_map_lines(char **lines, int start, int *last_non_empty)
{
	int	i;
	int	map_lines;
	int	found_empty_line;

	i = start;
	map_lines = 0;
	found_empty_line = 0;
	*last_non_empty = -1;
	while (lines[i])
	{
		if (!is_empty_line(lines[i]))
		{
			if (found_empty_line)
				error_exit("Error: empty line within map");
			map_lines++;
			*last_non_empty = i;
		}
		else if (map_lines > 0)
			found_empty_line = 1;
		i++;
	}
	if (found_empty_line && *last_non_empty < i - 1)
		error_exit("Error: empty line within map");
	return (map_lines);
}

void	allocate_fill_map(t_cub *cub, char **lines, int start, int map_lines)
{
	int	i;
	int	map_index;
	int	len;

	cub->map = malloc(sizeof(char *) * (map_lines + 1));
	if (!cub->map)
		error_exit("Malloc failed");
	i = start;
	map_index = 0;
	while (lines[i] && map_index < map_lines)
	{
		if (!is_empty_line(lines[i]))
		{
			len = ft_strlen(lines[i]);
			if (len > 0 && lines[i][len - 1] == '\n')
				lines[i][len - 1] = '\0';
			cub->map[map_index] = ft_strdup(lines[i]);
			if (!cub->map[map_index])
				error_exit("Malloc failed");
			map_index++;
		}
		i++;
	}
	cub->map[map_index] = NULL;
	cub->map_height = map_index;
}

static void	calculate_map_dimensions(t_cub *cub)
{
	int	k;
	int	len;

	cub->map_width = 0;
	k = 0;
	while (k < cub->map_height)
	{
		len = ft_strlen(cub->map[k]);
		if (len > cub->map_width)
			cub->map_width = len;
		k++;
	}
}

void	parse_and_validate_map(t_cub *cub, char **lines, int start_index)
{
	int	map_lines;
	int	last_non_empty_line;

	map_lines = count_map_lines(lines, start_index, &last_non_empty_line);
	if (map_lines == 0)
		error_exit("Map is empty");
	allocate_fill_map(cub, lines, start_index, map_lines);
	calculate_map_dimensions(cub);
	find_player_position(cub);
	check_map_closed(cub);
}
