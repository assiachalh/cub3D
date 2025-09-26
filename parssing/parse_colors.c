// 4 parse color
#include "../cub3d.h"


int	validate_rgb(int r, int g, int b)
{
	return (r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255);
}

int	is_valid_number_string(char *str)
{
	int i = 0;

	if (!str || !str[0])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int parse_colors(t_cub *cub, char *line)
{
    char **parts;
    char **rgb;
    char *trim_line;
    int r, g, b;

    if (!line)
        return (0);
    trim_line = ft_strtrim(line, " \n\t");
    if (!trim_line)
        return (0);
    parts = ft_split(trim_line, ' ');
    free(trim_line);
    if (!parts || !parts[0] || !parts[1] || parts[2] != NULL)
    {
        free_split(parts);
        return (0);
    }
    if (ft_strlen(parts[0]) != 1 || (parts[0][0] != 'F' && parts[0][0] != 'C'))
    {
        free_split(parts);
        return (0);
    }
    rgb = ft_split(parts[1], ',');
    if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3] != NULL)
    {
        free_split(parts);
        free_split(rgb);
        error_exit("Invalid color format - must be R,G,B");
    }
    if (rgb[0][0] == '\0' || rgb[1][0] == '\0' || rgb[2][0] == '\0')
    {
        free_split(parts);
        free_split(rgb);
        error_exit("Invalid color format - must be R,G,B");
    }
    if (!is_valid_number_string(rgb[0]) ||
        !is_valid_number_string(rgb[1]) ||
        !is_valid_number_string(rgb[2]))
    {
        free_split(parts);
        free_split(rgb);
        error_exit("RGB values must be valid positive numbers");
    }
    r = ft_atoi(rgb[0]);
    g = ft_atoi(rgb[1]);
    b = ft_atoi(rgb[2]);
    if (!validate_rgb(r, g, b))
    {
        free_split(parts);
        free_split(rgb);
        error_exit("RGB values must be between 0-255");
    }
    if (parts[0][0] == 'F')
    {
        if (cub->found_floor)
        {
            free_split(parts);
            free_split(rgb);
            error_exit("Duplicate floor color");
        }
        cub->floor_R = r;
        cub->floor_G = g;
        cub->floor_B = b;
        cub->found_floor = 1;
    }
    else if (parts[0][0] == 'C')
    {
        if (cub->found_ceiling)
        {
            free_split(parts);
            free_split(rgb);
            error_exit("Duplicate ceiling color");
        }
        cub->ceiling_R = r;
        cub->ceiling_G = g;
        cub->ceiling_B = b;
        cub->found_ceiling = 1;
    }
    free_split(parts);
    free_split(rgb);
    return (1);
}
// complete