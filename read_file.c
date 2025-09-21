// 1-- kan9rwa b get_next_line line by line
#include "cub3d.h"
#include <string.h>

// check extension
int check_extension_cub(char *filename)
{
    int len;

    if (!filename)
        return (0);
    len = ft_strlen(filename);
    if (len < 4)
        return (0);
    return (ft_strncmp(filename + len - 4, ".cub", 4) == 0);
}
// check arguments + open file
int check_and_open_file(int argc, char **argv)
{
    int fd;

    if (argc != 2)
        error_exit("Usage: ./cub3D map.cub");

    if (!check_extension_cub(argv[1]))
        error_exit("File must have .cub extension");

    fd = open(argv[1], O_RDONLY);
    if (fd < 0)
        error_exit("Cannot open file");

    return (fd);
}
