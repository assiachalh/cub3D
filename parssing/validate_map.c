#include "../cub3d.h"

void parse_and_validate_map(t_cub *cub, char **lines, int start_index)
{
    int i;
    int map_lines;
    int map_index;
   
    i = start_index;
    map_lines = 0;
    map_index = 0;
    while (lines[i])
    {
        if (!is_empty_line(lines[i]))
            map_lines++;
        i++;
    }
    if (map_lines == 0)
        error_exit("Map is empty");
    cub->map = malloc(sizeof(char *) * (map_lines + 1));
    if (!cub->map)
        error_exit("Malloc failed");
    i = start_index;
    while (lines[i])
    {
        if (!is_empty_line(lines[i]))
        {
            int len = ft_strlen(lines[i]);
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
    find_player_position(cub);
    validate_map_closed(cub);
}
//complete