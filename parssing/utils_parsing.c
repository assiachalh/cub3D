#include "../cub3d.h"

int is_empty_line(char *line)
{
    int i;

    i = 0;
    if (!line)
        return (1);
    while (line[i])
    {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
            return (0);
        i++;
    }
    return (1);
}
void initialize_cub(t_cub *cub)
{
    ft_memset(cub, 0, sizeof(t_cub));
    cub->floor_R = -1;
    cub->floor_G = -1;
    cub->floor_B = -1;
    cub->ceiling_R = -1;
    cub->ceiling_G = -1;
    cub->ceiling_B = -1;
    cub->player_x = -1;
    cub->player_y = -1;
}
void check_colors_textures(t_cub *cub)
{
    if (!cub->found_north)
        error_exit("missing North texture");
    if (!cub->found_south)
        error_exit("missing South texture");
    if (!cub->found_east)
        error_exit("missing East texture");
    if (!cub->found_west)
        error_exit("missing West texture");
    if (!cub->found_floor)
        error_exit("missing floor color");
    if (!cub->found_ceiling)
        error_exit("missing ceiling color");
}

//comlete