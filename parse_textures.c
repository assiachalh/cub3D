// 3 parse texture
#include "cub3d.h"

int validate_texture_path(char *path)
{
    int fd;
    
    if (!path || ft_strlen(path) == 0)
        return (0);
    
    fd = open(path, O_RDONLY);
    if (fd < 0)
        return (0);
    
    close(fd);
    return (1);
}

int parse_texture(t_cub *cub, char *line)
{
    char *path;
    char *trimmed_line;
    
    if (!line)
        return (0);
        
    trimmed_line = ft_strtrim(line, " \n\t");
    if (!trimmed_line)
        return (0);
    
    if (ft_strncmp(trimmed_line, "NO ", 3) == 0)
    {
        if (cub->found_north)
        {
            free(trimmed_line);
            error_exit("Duplicate North texture");
        }
        path = ft_strtrim(trimmed_line + 3, " \n\t");
        if (!validate_texture_path(path))
        {
            free(trimmed_line);
            free(path);
            error_exit("Invalid North texture path");
        }
        cub->tex_north = path;
        cub->found_north = 1;
    }
    else if (ft_strncmp(trimmed_line, "SO ", 3) == 0)
    {
        if (cub->found_south)
        {
            free(trimmed_line);
            error_exit("Duplicate South texture");
        }
        path = ft_strtrim(trimmed_line + 3, " \n\t");
        if (!validate_texture_path(path))
        {
            free(trimmed_line);
            free(path);
            error_exit("Invalid South texture path");
        }
        cub->tex_south = path;
        cub->found_south = 1;
    }
    else if (ft_strncmp(trimmed_line, "WE ", 3) == 0)
    {
        if (cub->found_west)
        {
            free(trimmed_line);
            error_exit("Duplicate West texture");
        }
        path = ft_strtrim(trimmed_line + 3, " \n\t");
        if (!validate_texture_path(path))
        {
            free(trimmed_line);
            free(path);
            error_exit("Invalid West texture path");
        }
        cub->tex_west = path;
        cub->found_west = 1;
    }
    else if (ft_strncmp(trimmed_line, "EA ", 3) == 0)
    {
        if (cub->found_east)
        {
            free(trimmed_line);
            error_exit("Duplicate East texture");
        }
        path = ft_strtrim(trimmed_line + 3, " \n\t");
        if (!validate_texture_path(path))
        {
            free(trimmed_line);
            free(path);
            error_exit("Invalid East texture path");
        }
        cub->tex_east = path;
        cub->found_east = 1;
    }
    else
    {
        free(trimmed_line);
        return (0);
    }
    free(trimmed_line);
    return (1);
}
