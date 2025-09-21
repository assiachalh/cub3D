#ifndef CUB3D_H
#define CUB3D_h

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>

typedef struct s_cub
{
    //texture
    char *tex_north;
    char *tex_west;
    char *tex_east;
    char *tex_south;
    //color
    int floor_R;
    int floor_G;
    int floor_B;
    int ceiling_R;
    int ceiling_G;
    int ceiling_B;
    //position
    int player_dir;
    int player_x;
    int player_y;
    //flags
    int found_player;
    int found_north;
    int found_south;
    int found_east;
    int found_west;
    int found_floor;
    int found_ceiling;
    int start_map;
}t_cub;

//read_file
int check_extension_cub(char *filename);
int check_and_open_file(int argc, char **argv);

//utils
size_t	ft_strlen(const char *s);
int ft_strcmp(char *s1, char *s2);


#endif