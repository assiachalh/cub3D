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
char **split_commas(char *s)
{
    int i;
    char **arr = malloc(sizeof(char*) * 4);
    i = 0;
    char *tok = strtok(s, ",");
    while (tok && i < 3)
    {
        arr[i++] = ft_strtrim(tok, " \t");
        tok = strtok(NULL, ",");
    }
    arr[i] = NULL;
    return arr;
}

int parse_colors(t_cub *cub, char *line)
{
    char *trim_line;
    char identifier;
    char *color_str;
    int commas;
    int i;
    char **rgb_parts;
    int count;
    int r,g,b;

    if (!line || !*line)
        error_exit("Empty color line");
    trim_line = ft_strtrim(line, " \n\t");
    if (!trim_line || !*trim_line)
        error_exit("Empty color line after trim");
    identifier = trim_line[0];
    if ((identifier != 'F' && identifier != 'C') || 
        (trim_line[1] && !isspace((unsigned char)trim_line[1])))
    {
        free(trim_line);
        error_exit("Invalid color identifier (must be F or C)");
    }
    color_str = ft_strtrim(trim_line + 1, " \t");
    free(trim_line);
    if (!color_str || !*color_str)
        error_exit("Empty color values");
    commas = 0;
    i = 0;
    while (color_str[i])
    {
        if (color_str[i] == ',') commas++;
        i++;
    }
    if (commas != 2)
    {
        free(color_str);
        error_exit("Invalid color format - must be R,G,B");
    }
    rgb_parts = split_commas(color_str);
    free(color_str);
    count = 0;
    while (rgb_parts[count]) count++;
    if (count != 3)
    {
        free_split(rgb_parts);
        error_exit("Invalid color format - must be R,G,B");
    }
    i = 0;
    while (i < 3)
    {
        if (!is_valid_number_string(rgb_parts[i]))
        {
            free_split(rgb_parts);
            error_exit("RGB values must be valid positive numbers");
        }
        i++;
    }
    r = atoi(rgb_parts[0]);
    g = atoi(rgb_parts[1]);
    b = atoi(rgb_parts[2]);
    free_split(rgb_parts);
    if (!validate_rgb(r, g, b))
        error_exit("RGB values must be between 0-255");
    if (identifier == 'F')
    {
        if (cub->found_floor)
            error_exit("Duplicate floor color");
        cub->floor_R = r;
        cub->floor_G = g;
        cub->floor_B = b;
        cub->found_floor = 1;
    }
    else
    {
        if (cub->found_ceiling)
            error_exit("Duplicate ceiling color");
        cub->ceiling_R = r;
        cub->ceiling_G = g;
        cub->ceiling_B = b;
        cub->found_ceiling = 1;
    }
    return 1;
}
//complete