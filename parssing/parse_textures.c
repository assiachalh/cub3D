// 3 parse texture
#include "../cub3d.h"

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
    char *trim_line;
    
    if (!line)
        return (0);
        
    trim_line = ft_strtrim(line, " \n\t");
    if (!trim_line || ft_strlen(trim_line) < 3)
    {
        if (trim_line) free(trim_line);
        return (0);
    }
    
    // North texture
    if (ft_strncmp(trim_line, "NO ", 3) == 0)
    {
        if (cub->found_north)
        {
            free(trim_line);
            error_exit("Duplicate North texture");
        }
        path = ft_strtrim(trim_line + 3, " \n\t");
        if (!path || ft_strlen(path) == 0)
        {
            free(trim_line);
            if (path) free(path);
            error_exit("Empty North texture path");
        }
        if (!validate_texture_path(path))
        {
            free(trim_line);
            free(path);
            error_exit("Invalid North texture path");
        }
        cub->tex_north = path;
        cub->found_north = 1;
        free(trim_line);
        return (1);
    }
    
    // South texture
    else if (ft_strncmp(trim_line, "SO ", 3) == 0)
    {
        if (cub->found_south)
        {
            free(trim_line);
            error_exit("Duplicate South texture");
        }
        path = ft_strtrim(trim_line + 3, " \n\t");
        if (!path || ft_strlen(path) == 0)
        {
            free(trim_line);
            if (path) free(path);
            error_exit("Empty South texture path");
        }
        if (!validate_texture_path(path))
        {
            free(trim_line);
            free(path);
            error_exit("Invalid South texture path");
        }
        cub->tex_south = path;
        cub->found_south = 1;
        free(trim_line);
        return (1);
    }
    
    // West texture
    else if (ft_strncmp(trim_line, "WE ", 3) == 0)
    {
        if (cub->found_west)
        {
            free(trim_line);
            error_exit("Duplicate West texture");
        }
        path = ft_strtrim(trim_line + 3, " \n\t");
        if (!path || ft_strlen(path) == 0)
        {
            free(trim_line);
            if (path) free(path);
            error_exit("Empty West texture path");
        }
        if (!validate_texture_path(path))
        {
            free(trim_line);
            free(path);
            error_exit("Invalid West texture path");
        }
        cub->tex_west = path;
        cub->found_west = 1;
        free(trim_line);
        return (1);
    }
    
    // East texture
    else if (ft_strncmp(trim_line, "EA ", 3) == 0)
    {
        if (cub->found_east)
        {
            free(trim_line);
            error_exit("Duplicate East texture");
        }
        path = ft_strtrim(trim_line + 3, " \n\t");
        if (!path || ft_strlen(path) == 0)
        {
            free(trim_line);
            if (path) free(path);
            error_exit("Empty East texture path");
        }
        if (!validate_texture_path(path))
        {
            free(trim_line);
            free(path);
            error_exit("Invalid East texture path");
        }
        cub->tex_east = path;
        cub->found_east = 1;
        free(trim_line);
        return (1);
    }
    
    free(trim_line);
    return (0);
}
//complete