#ifndef CUB3D_H
#define CUB3D_H

#include "get_next_line/get_next_line.h"
#include "minilibx-linux/mlx.h"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include "libft/libft.h"
#include <fcntl.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define M_PI 3.14159265358979323846

#define left_key 65361
#define right_key 65363
#define speed 10
 
#define speed_rot 0.05

#define W_KEY XK_w
#define A_KEY XK_a
#define S_KEY XK_s
#define D_KEY XK_d
#define ESC_KEY XK_Escape

#define TILE 64
#define EPS 0.00001

typedef struct s_keys
{
    int w;
    int a;
    int d;
    int s;
    int left;
    int right;
    double n_x;
    double n_y;
} t_keys;
typedef struct s_rays
{
    double x;
    double y;
    double step_y;
    double step_x;
    double distance;
    char c;
    int is_door;
} t_rays;
typedef struct s_pinfo
{
    int x;
    int y;
    double x_r;
    double y_r;
    double angle;
    int w;
    int h;
    char position;
} t_pinfo;

typedef struct s_game
{
    double fov;
    int sc_w;
    int sc_h;
    double distance_plan;
    double const_op;
    int start_w;
    int end_w;
    double h_line;
} t_game;
typedef struct s_textures
{
    char    *path;
    void *img;
    char *add;
    int w;
    int h;
    int bpp;
    int len_line;
    int endian;
} t_textures;
typedef struct s_map
{
    void *mlx;
    void *window;
    void *img;
    char *addr;
    int bpp;
    int len_line;
    int endian;
    char **map2d;
    int     f_color;
    int     s_color;
    t_pinfo *player;
    t_game *d3D;
    t_rays *ray;
    t_keys *key;
    t_textures *n;
    t_textures *s;
    t_textures *e;
    t_textures *w;
    t_textures	*door_tex;
} t_map;
////////// [parsing part]
typedef struct s_cub
{
	// texture
	char	*tex_north;
	char	*tex_west;
	char	*tex_east;
	char	*tex_south;
    char    *tex_door; //bonus
	// color
	int		floor_r;
	int		floor_g;
	int		floor_b;
	int		ceiling_r;
	int		ceiling_g;
	int		ceiling_b;
	// player info
	int		player_dir;
	int		player_x;
	int		player_y;
	// flags
	int		found_player;
	int		found_north;
	int		found_south;
	int		found_east;
	int		found_west;
	int		found_floor;
	int		found_ceiling;
	int		start_map;
    int     found_door; //bonus
	// map
	char	**map;
	int		map_height;
	int		map_width;
}			t_cub;

///////////parsing part 


// read_file
int			check_extension_cub(char *filename);
int			check_and_open_file(int argc, char **argv);
// error
void		error_exit(char *msg);
// helper
int			is_empty_line(char *line);
void		initialize_cub(t_cub *cub);
void		check_colors_textures(t_cub *cub);
void		free_textures(char **ptr);
void		free_split(char **arr);
// parse colors
int			parse_colors(t_cub *cub, char *line);
int			validate_rgb(int r, int g, int b);
int			is_color(char *line);
int			has_spaces(char *str);
int			count_commas(char *str);
int			has_extra_content(char *color_str);
void		validate_rgb_parts(char **rgb_parts);

// parse textures
int			check_path(char *path);
int			parse_texture(t_cub *cub, char *line);
// map
void		parse_and_validate_map(t_cub *cub, char **lines, int start_index);
void		check_map_closed(t_cub *cub);
int			is_valid_map_char(char c);
void		find_player_position(t_cub *cub);
void		free_map(char **map);
void		free_all_lines(char **lines);
void		check_position(t_cub *cub, int i, int j);

//////////game part 

void start_game(t_map *map , t_cub *cub);
int strat_3d(t_map *map);
int finish(t_map *map);
int is_left(double angle);
int is_down(double angle);
int inside_map(t_map *map, double x, double y);
t_rays *find_distance(t_map *map, double angle);
void initialize_data_structs(t_map *map, t_cub *cub);
void normalize_angle(double *angle);
void handle_moves(t_map *map);
void handle_rotate(t_map *map);
int handler_keys_1(int keycode, t_map *map);
int handler_keys_2(int keycode, t_map *map);
void load_images(t_map *map);
void draw_wall(t_map *map, int *y, int x, double tmp_angle);
void draw_sky(t_map *map, int *y, int x);
void draw_floor(t_map *map, int *y, int x);
int	rgb_to_int(int r, int g, int b);

////part bonus
void	draw_minimap(t_map *map);
void	toggle_door(t_map *map);
int	get_door_color(t_map *map, int tx_y);
#endif