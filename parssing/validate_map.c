#include "../cub3d.h"

void parse_and_validate_map(t_cub *cub, char **lines, int start_index)
{
    int i = start_index;
    int map_lines = 0;
    int map_index = 0;
    int k;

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
    cub->map_height = map_index;
    cub->map_width = 0;
    k = 0;
    while (k < cub->map_height)
    {
        int len = ft_strlen(cub->map[k]);
        if (len > cub->map_width)
            cub->map_width = len;
        k++;
    }
    find_player_position(cub);
    check_map_closed(cub);
}
//complete