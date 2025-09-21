// 2 read file line b line
#include "cub3d.h"

int main(int argc, char **argv)
{
    int fd;
    char *line;
    t_cub cub;
    
    fd = check_and_open_file(argc, argv);
    if (fd < 0)
        return (1);
    initialize_cub(&cub);
    while ((line = get_next_line(fd)) != NULL)
    {
        if (is_empty_line(line))
        {
            free(line);
            continue;
        }
        if (parse_texture(&cub, line))
            printf("Parsed texture: %s", line);
        else if ((line[0] == 'F' || line[0] == 'C') && parse_colors(&cub, line))
            printf("Parsed color: %s", line);
        else
            printf("Possible map line: %s", line);
        free(line);
    }
    close(fd);
    check_colors_textures(&cub);
    free_cub_textures(&cub);
    
    return (0);
}
