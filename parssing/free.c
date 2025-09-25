#include "../cub3d.h"

void free_textures(char **ptr)
{
    if (*ptr)
    {
        free(*ptr);
        *ptr = NULL;
    }
}

void    free_split(char **arr)
{
    int i;

    if (!arr)
        return ;
    i = 0;
    while (arr[i])
    {
        free(arr[i]);
        i++;
    }
    free(arr);
}
void free_map(char **map)
{
    int i;
    
    i = 0;
    if (!map)
        return;
    while (map[i])
    {
        free(map[i]);
        i++;
    }
    free(map);
}
void free_all_lines(char **lines)
{
    int i;
    
    i = 0;
    if (!lines)
        return;
    while (lines[i])
    {
        free(lines[i]);
        i++;
    }
    free(lines);
}
//complete