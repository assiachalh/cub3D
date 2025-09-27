#ifndef CUB3D_H
#define CUB3D_H

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include "get_next_line/get_next_line.h"
#include "libft/libft.h"
#include <string.h>
#include <ctype.h>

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
    //player info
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
    //map
    char **map;
    int map_height;
    int map_width;
}t_cub;

//read_file
int check_extension_cub(char *filename);
int check_and_open_file(int argc, char **argv);

//error
void error_exit(char *msg);

//helper
int is_empty_line(char *line);
void initialize_cub(t_cub *cub);
void check_colors_textures(t_cub *cub);
void free_textures(char **ptr);
void    free_split(char **arr);

//parse colors
int parse_colors(t_cub *cub, char *line);
int validate_rgb(int r, int g, int b);
int is_color_line(char *line);
//parse textures
int validate_texture_path(char *path);
int parse_texture(t_cub *cub, char *line);
//map
void parse_and_validate_map(t_cub *cub, char **lines, int start_index);
void check_map_closed(t_cub *cub);
int is_valid_map_char(char c);
void find_player_position(t_cub *cub);
void free_map(char **map);
void free_all_lines(char **lines);



#endif