// 4 parse color
#include "../cub3d.h"

int validate_rgb(int r, int g, int b)
{
    return (r >= 0 && r <= 255 && g >= 0 
    && g <= 255 && b >= 0 && b <= 255);
}

int is_valid_number_string(char *str)
{
    if (!str || !*str)
        return (0);
    while (*str)
    {
        if (*str < '0' || *str > '9')
            return (0);
        str++;
    }
    return (1);
}

int parse_colors(t_cub *cub, char *line)
{
    char *trim_line;
    char **rgb_parts;
    int r, g, b;
    char identifier;
    char *color_str;
    int i;
    int comma_count;

    if (!line || !*line)
        error_exit("Empty color line");
    trim_line = ft_strtrim(line, " \n\t");
    if (!trim_line || !*trim_line)
    {
        if (trim_line) free(trim_line);
        error_exit("Empty color line after trim");
    }
    identifier = trim_line[0];
    if (identifier != 'F' && identifier != 'C')
    {
        free(trim_line);
        error_exit("Invalid color identifier (must be F or C)");
    }
    color_str = ft_strtrim(trim_line + 1, " \t");
    free(trim_line);
    if (!color_str || !*color_str)
    {
        if (color_str) free(color_str);
        error_exit("Empty color values");
    }
    i = 0;
    while (color_str[i])
    {
        if (color_str[i] != ',' && color_str[i] != ' ' && 
            (color_str[i] < '0' || color_str[i] > '9'))
        {
            free(color_str);
            error_exit("Invalid color format - must be R,G,B");
        }
        i++;
    }
    comma_count = 0;
    i = 0;
    while (color_str[i])
    {
        if (color_str[i] == ',')
            comma_count++;
        i++;
    }
    if (comma_count != 2)
    {
        free(color_str);
        error_exit("Invalid color format - must be R,G,B");
    }
    rgb_parts = ft_split(color_str, ',');
    free(color_str);
    if (!rgb_parts)
        error_exit("Memory allocation failed");
    i = 0;
    while (rgb_parts[i])
    {
        char *trimmed = ft_strtrim(rgb_parts[i], " \t");
        free(rgb_parts[i]);
        rgb_parts[i] = trimmed;
        i++;
    }
    i = 0;
    while (rgb_parts[i]) i++;
    if (i != 3)
    {
        free_split(rgb_parts);
        error_exit("Invalid color format - must be R,G,B");
    }
    i = 0;
    while (i < 3)
    {
        if (!rgb_parts[i] || !*rgb_parts[i] || !is_valid_number_string(rgb_parts[i]))
        {
            free_split(rgb_parts);
            error_exit("RGB values must be valid positive numbers");
        }
        i++;
    }
    r = ft_atoi(rgb_parts[0]);
    g = ft_atoi(rgb_parts[1]);
    b = ft_atoi(rgb_parts[2]);
    if (!validate_rgb(r, g, b))
    {
        free_split(rgb_parts);
        error_exit("RGB values must be between 0-255");
    }
    if (identifier == 'F')
    {
        if (cub->found_floor)
        {
            free_split(rgb_parts);
            error_exit("Duplicate floor color");
        }
        cub->floor_R = r;
        cub->floor_G = g;
        cub->floor_B = b;
        cub->found_floor = 1;
    }
    else
    {
        if (cub->found_ceiling)
        {
            free_split(rgb_parts);
            error_exit("Duplicate ceiling color");
        }
        cub->ceiling_R = r;
        cub->ceiling_G = g;
        cub->ceiling_B = b;
        cub->found_ceiling = 1;
    }
    free_split(rgb_parts);
    return (1);
}
//complete