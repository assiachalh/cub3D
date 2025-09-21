#include "cub3d.h"

int is_empty_line(char *line)
{
    int i = 0;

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
    cub->tex_north = NULL;
    cub->tex_south = NULL;
    cub->tex_east = NULL;
    cub->tex_west = NULL;
    cub->floor_R = -1;
    cub->floor_G = -1;
    cub->floor_B = -1;
    cub->ceiling_R = -1;
    cub->ceiling_G = -1;
    cub->ceiling_B = -1;
    cub->player_dir = 0;
    cub->player_x = -1;
    cub->player_y = -1;
    cub->found_player = 0;
    cub->found_north = 0;
    cub->found_south = 0;
    cub->found_east = 0;
    cub->found_west = 0;
    cub->found_floor = 0;
    cub->found_ceiling = 0;
    cub->start_map = 0;
}
void check_colors_textures(t_cub *cub)
{
    if (!cub->found_north)
        error_exit("Missing North texture");
    if (!cub->found_south)
        error_exit("Missing South texture");
    if (!cub->found_east)
        error_exit("Missing East texture");
    if (!cub->found_west)
        error_exit("Missing West texture");
    if (!cub->found_floor)
        error_exit("Missing floor color");
    if (!cub->found_ceiling)
        error_exit("Missing ceiling color");
}

void free_cub_textures(t_cub *cub)
{
    if (cub->tex_north)
    {
        free(cub->tex_north);
        cub->tex_north = NULL;
    }
    if (cub->tex_south)
    {
        free(cub->tex_south);
        cub->tex_south = NULL;
    }
    if (cub->tex_east)
    {
        free(cub->tex_east);
        cub->tex_east = NULL;
    }
    if (cub->tex_west)
    {
        free(cub->tex_west);
        cub->tex_west = NULL;
    }
}
