// parse map
#include "../cub3d.h"

int is_valid_map_char(char c)
{
    return (c == '0' || c == '1' || c == 'N' || c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

void find_player_position(t_cub *cub)
{
    int i, j, count;

    count = 0;
    i = 0;
    while (cub->map[i])
    {
        j = 0;
        while (cub->map[i][j])
        {
            if (cub->map[i][j] == 'N' || cub->map[i][j] == 'S' ||
                cub->map[i][j] == 'E' || cub->map[i][j] == 'W')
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
        error_exit("Error: No player position found in map");
    if (count > 1)
        error_exit("Error: Multiple player positions found in map");
}

void check_map_closed(t_cub *cub)
{
    int i, j, h, w;
    char c, up, down, left, right;

    h = cub->map_height;
    w = cub->map_width;
    
    i = 0;
    while (i < h)
    {
        j = 0;
        while (j < w)
        {
            // Get current character
            if (j < (int)ft_strlen(cub->map[i]))
                c = cub->map[i][j];
            else
                c = ' ';
            
            // Validate character
            if (!is_valid_map_char(c))
                error_exit("Error: Invalid character found in map");
            
            // Check if it's a walkable space (0 or player)
            if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
            {
                // Check if it's on the border
                if (i == 0 || i == h - 1 || j == 0 || j == w - 1)
                    error_exit("Error: Map is not closed - walkable space at border");
                
                // Get surrounding characters
                up = (j < (int)ft_strlen(cub->map[i - 1])) ? cub->map[i - 1][j] : ' ';
                down = (j < (int)ft_strlen(cub->map[i + 1])) ? cub->map[i + 1][j] : ' ';
                left = (j - 1 >= 0 && j - 1 < (int)ft_strlen(cub->map[i])) ? cub->map[i][j - 1] : ' ';
                right = (j + 1 < (int)ft_strlen(cub->map[i])) ? cub->map[i][j + 1] : ' ';
                
                // Check if any surrounding space is empty
                if (up == ' ' || down == ' ' || left == ' ' || right == ' ')
                    error_exit("Error: Map is not closed - space adjacent to walkable area");
            }
            j++;
        }
        i++;
    }
}
//comlete