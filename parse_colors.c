// 4 parse color
#include "cub3d.h"

int validate_rgb(int r, int g, int b)
{
    return (r >= 0 && r <= 255 && g >= 0 
    && g <= 255 && b >= 0 && b <= 255);
}

int parse_colors(t_cub *cub, char *line)
{
    char **parts;
    char **rgb;
    char *trimmed_line;
    int r, g, b;
    
    if (!line)
        return (0);
    trimmed_line = ft_strtrim(line, " \n\t");
    if (!trimmed_line)
        return (0);
    parts = ft_split(trimmed_line, ' ');
    free(trimmed_line);
    if (!parts || !parts[0] || !parts[1])
    {
        free_split(parts);
        return (0);
    }
    rgb = ft_split(parts[1], ',');
    if (!rgb || !rgb[0] || !rgb[1] || !rgb[2] || rgb[3] != NULL)
    {
        free_split(parts);
        free_split(rgb);
        error_exit("Invalid color format");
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
    if (ft_strncmp(parts[0], "F", 1) == 0)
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
    else if (ft_strncmp(parts[0], "C", 1) == 0)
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
    else
    {
        free_split(parts);
        free_split(rgb);
        return (0);
    }
    free_split(parts);
    free_split(rgb);
    return (1);
}
