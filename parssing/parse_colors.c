// 4 parse color
#include "../cub3d.h"

// Fixed color parsing functions
int validate_rgb(int r, int g, int b)
{
    return (r >= 0 && r <= 255 && g >= 0 
        && g <= 255 && b >= 0 && b <= 255);
}

int is_valid_number_string(char *str)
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

int has_spaces_in_string(char *str)
{
    int i = 0;
    while (str[i])
    {
        if (str[i] == ' ' || str[i] == '\t')
            return (1);
        i++;
    }
    return (0);
}

int count_commas(char *str)
{
    int count = 0;
    int i = 0;
    while (str[i])
    {
        if (str[i] == ',')
            count++;
        i++;
    }
    return count;
}

int has_extra_content(char *color_str)
{
    int i = 0;
    int last_digit_pos = -1;
    int comma_count = 0;
    
    while (color_str[i])
    {
        if (color_str[i] == ',')
            comma_count++;
        else if (color_str[i] >= '0' && color_str[i] <= '9' && comma_count >= 2)
            last_digit_pos = i;
        i++;
    }
    if (last_digit_pos >= 0)
    {
        i = last_digit_pos + 1;
        while (color_str[i])
        {
            if (color_str[i] != ' ' && color_str[i] != '\t' && color_str[i] != '\n')
                return (1);
            i++;
        }
    }
    return (0);
}

int is_color_line(char *line)
{
    char *trim_line;
    int result = 0;
    
    if (!line || !*line)
        return (0);
        
    trim_line = ft_strtrim(line, " \n\t");
    if (trim_line && *trim_line)
    {
        if ((trim_line[0] == 'F' || trim_line[0] == 'C') && 
            (trim_line[1] == ' ' || trim_line[1] == '\t' || trim_line[1] == '\0'))
            result = 1;
    }
    if (trim_line)
        free(trim_line);
    return result;
}

int parse_colors(t_cub *cub, char *line)
{
    char *trim_line;
    char **rgb_parts;
    int r, g, b;
    char identifier;
    char *color_str;
    int i;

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
    if (trim_line[1] == '\0')
    {
        free(trim_line);
        error_exit("Empty color values");
    }
    if (trim_line[1] != ' ' && trim_line[1] != '\t')
    {
        free(trim_line);
        error_exit("Invalid color identifier (must be F or C)");
    }
    if (identifier == 'F' && cub->found_floor)
    {
        free(trim_line);
        error_exit("Duplicate floor color");
    }
    if (identifier == 'C' && cub->found_ceiling)
    {
        free(trim_line);
        error_exit("Duplicate ceiling color");
    }
    color_str = ft_strtrim(trim_line + 1, " \t");
    free(trim_line);
    if (!color_str || !*color_str)
    {
        if (color_str) free(color_str);
        error_exit("Empty color values");
    }
    if (has_extra_content(color_str))
    {
        free(color_str);
        error_exit("Invalid color format - extra content after RGB values");
    }
    int comma_count = count_commas(color_str);
    if (comma_count != 2)
    {
        free(color_str);
        error_exit("Invalid color format - must have exactly two commas");
    }
    rgb_parts = ft_split(color_str, ',');
    free(color_str);
    if (!rgb_parts)
        error_exit("Memory allocation failed");
    i = 0;
    while (rgb_parts[i]) i++;
    if (i != 3)
    {
        free_split(rgb_parts);
        error_exit("Invalid color format - must have exactly three values");
    }
    i = 0;
    while (i < 3)
    {
        if (!rgb_parts[i] || !*rgb_parts[i])
        {
            free_split(rgb_parts);
            error_exit("Invalid color format - empty RGB value");
        }
        if (has_spaces_in_string(rgb_parts[i]))
        {
            free_split(rgb_parts);
            error_exit("Invalid color format - spaces in RGB value");
        }
        if (!is_valid_number_string(rgb_parts[i]))
        {
            free_split(rgb_parts);
            error_exit("Invalid color format - RGB value must be a positive integer");
        }
        i++;
    }
    r = ft_atoi(rgb_parts[0]);
    g = ft_atoi(rgb_parts[1]);
    b = ft_atoi(rgb_parts[2]);
    if (!validate_rgb(r, g, b))
    {
        free_split(rgb_parts);
        error_exit("Invalid color format - RGB values must be between 0-255");
    }
    if (identifier == 'F')
    {
        cub->floor_R = r;
        cub->floor_G = g;
        cub->floor_B = b;
        cub->found_floor = 1;
    }
    else
    {
        cub->ceiling_R = r;
        cub->ceiling_G = g;
        cub->ceiling_B = b;
        cub->found_ceiling = 1;
    }
    free_split(rgb_parts);
    return (1);
}
//complete