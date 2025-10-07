NAME = cub3D

SRC = \
		main.c\
		get_next_line/get_next_line_utils.c\
		get_next_line/get_next_line.c\
		game/dda_algo.c\
		game/handler_keys.c\
		game/initialize_data.c\
		game/new_draw.c\
		game/utils.c\
		game/textures.c\
		game/draw.c \
        parssing/utils_colors.c \
        parssing/utils_parsing.c \
        parssing/parse_colors.c \
        parssing/parse_textures.c \
        parssing/read_file.c \
		parssing/parse_map.c \
		parssing/validate_map.c \
		parssing/free.c \
		parssing/utils_validate.c \
		bonus/minimap.c \
		bonus/doors.c


MLX = ./minilibx-linux/libmlx_Linux.a
LIBFT   = libft/libft.a

OBJ = $(SRC:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra  -Werror  -Iincludes -fsanitize=address -g3

all: $(NAME)

$(NAME):  $(MLX) $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) -lX11 -lXext $(OBJ) $(LIBFT) -lm $(MLX) -o $(NAME) 

$(LIBFT):
	make -C libft

$(MLX) :
	make -C ./minilibx-linux

clean:
	rm -f $(OBJ)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean



re: fclean all

.SECONDARY : $(OBJ)