/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_colors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 14:20:52 by aschalh           #+#    #+#             */
/*   Updated: 2025/10/02 15:18:24 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	has_spaces(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == ' ' || str[i] == '\t')
			return (1);
		i++;
	}
	return (0);
}

int	count_commas(char *str)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == ',')
			count++;
		i++;
	}
	return (count);
}

static int	find_last_digit_pos(char *color_str)
{
	int	i;
	int	last_digit_pos;
	int	comma_count;

	i = 0;
	last_digit_pos = -1;
	comma_count = 0;
	while (color_str[i])
	{
		if (color_str[i] == ',')
			comma_count++;
		else if (color_str[i] >= '0' && color_str[i] <= '9' && comma_count >= 2)
			last_digit_pos = i;
		i++;
	}
	return (last_digit_pos);
}

int	has_extra_content(char *color_str)
{
	int	last_digit_pos;
	int	i;

	last_digit_pos = find_last_digit_pos(color_str);
	if (last_digit_pos >= 0)
	{
		i = last_digit_pos + 1;
		while (color_str[i])
		{
			if (color_str[i] != ' ' && color_str[i] != '\t'
				&& color_str[i] != '\n')
				return (1);
			i++;
		}
	}
	return (0);
}

int	is_color(char *line)
{
	char	*trim_line;
	int		result;

	result = 0;
	if (!line || !*line)
		return (0);
	trim_line = ft_strtrim(line, " \n\t");
	if (trim_line && *trim_line)
	{
		if ((trim_line[0] == 'F' || trim_line[0] == 'C') && (trim_line[1] == ' '
				|| trim_line[1] == '\t' || trim_line[1] == '\0'))
			result = 1;
	}
	if (trim_line)
		free(trim_line);
	return (result);
}
