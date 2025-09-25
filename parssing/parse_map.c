// parse map
#include "../cub3d.h"

int is_valid_map_char(char c)
{
    if (c == '0' || c == '1' || c == 'N'
        || c == 'S' || c == 'E' || c == 'W' || c == ' ')
        return (1);
    return (0);
}

void find_player(t_cub *cub)
{
    int i;
    int j;
    int count;

    i = 0;
    count = 0;
    while (cub->map[i])
    {
        j = 0;
        while (cub->map[i][j])
        {
            if (cub->map[i][j] == 'N' || cub->map[i][j] == 'S'
                || cub->map[i][j] == 'E' || cub->map[i][j] == 'W')
            {
                count++;
                cub->player_x = j;
                cub->player_y = i;
                cub->player_dir = cub->map[i][j];
            }
            j++;
        }
        i++;
    }
    if (count == 0)
        error_exit("Error: no player in map");
    if (count > 1)
        error_exit("Error: multiple players in map");
}

void check_map_closed(t_cub *cub)
{
    int i;
    int j;
    int h;
    int w;
    char up;
    char down;
    char left;
    char right;
    char c;

    h = cub->map_height;
    w = cub->map_width;
    i = 0;
    while (i < h)
    {
        j = 0;
        while (j < w)
        {
            char c;
            if (j < (int)ft_strlen(cub->map[i]))
                c = cub->map[i][j];
            else
                c = ' ';
            if (!is_valid_map_char(c))
                error_exit("Error: invalid char in map");
            if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
            {
                if (i == 0 || i == h - 1 || j == 0 || j == w - 1)
                    error_exit("Error: map not closed by walls");
                if (j < (int)ft_strlen(cub->map[i - 1]))
                    up = cub->map[i - 1][j];
                else
                    up = ' ';
                if (j < (int)ft_strlen(cub->map[i + 1]))
                    down = cub->map[i + 1][j];
                else
                    down = ' ';
                if (j - 1 >= 0 && j - 1 < (int)ft_strlen(cub->map[i]))
                    left = cub->map[i][j - 1];
                else
                    left = ' ';
                if (j + 1 < (int)ft_strlen(cub->map[i]))
                    right = cub->map[i][j + 1];
                else
                    right = ' ';
                if (up == ' ' || down == ' ' || left == ' ' || right == ' ')
                    error_exit("Error: space near 0 or player");
            }
            j++;
        }
        i++;
    }
}
//comlete