// 2 read file line b line
#include "cub3d.h"

#define MAX_LINES 1000

int main(int argc, char **argv)
{
    int fd;
    char *line;
    char *all_lines[MAX_LINES];
    int lines_count = 0;
    t_cub cub;
    int map_start_index = -1;
    int i;

    fd = check_and_open_file(argc, argv);
    if (fd < 0)
        return (1);
    initialize_cub(&cub);
    while ((line = get_next_line(fd)) != NULL)
    {
        if (lines_count >= MAX_LINES)
            error_exit("Too many lines in map file");
        all_lines[lines_count++] = line;
    }
    close(fd);
    all_lines[lines_count] = NULL;
    i = 0;
    while (i < lines_count)
    {
        if (is_empty_line(all_lines[i]))
        {
            i++;
            continue;
        }
        if (parse_texture(&cub, all_lines[i]))
            printf("Parsed texture: %s\n", all_lines[i]);
        else if ((all_lines[i][0] == 'F' || all_lines[i][0] == 'C') &&
                 parse_colors(&cub, all_lines[i]))
            printf("Parsed color: %s\n", all_lines[i]);
        else
        {
            if (cub.found_north && cub.found_south &&
                cub.found_east && cub.found_west &&
                cub.found_floor && cub.found_ceiling)
            {
                map_start_index = i;
                break;
            }
            else
                error_exit("Invalid line or incomplete texture/color configuration");
        }
        i++;
    }
    check_colors_textures(&cub);
    if (map_start_index != -1)
    {
        parse_and_validate_map(&cub, all_lines, map_start_index);
        printf("Map parsed successfully!\n");
        printf("Player at position (%d, %d) facing %c\n",
               cub.player_x, cub.player_y, cub.player_dir);
    }
    else
        error_exit("No map found in file");
    i = 0;
    while (i < lines_count)
    {
        free(all_lines[i]);
        i++;
    }
    free_textures(&cub.tex_north);
    free_textures(&cub.tex_south);
    free_textures(&cub.tex_west);
    free_textures(&cub.tex_east);
    free_map(cub.map);
    printf("Parsing completed successfully!\n");
    return (0);
}

