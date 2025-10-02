NAME    = cub3D
CC      = cc
CFLAGS  = -Wall -Wextra -Werror -Iincludes #-g3 #-fsanitize=address
#MLX     = -Lmlx -lmlx -lXext -lX11 -lm -lz
LIBFT   = libft/libft.a

SRCS    = \
          main.c \
          parssing/utils_colors.c \
          parssing/utils_parsing.c \
          parssing/parse_colors.c \
          parssing/parse_textures.c \
          parssing/read_file.c \
          ./get_next_line/get_next_line.c \
		  parssing/parse_map.c \
		  parssing/validate_map.c \
		  parssing/free.c \
		  parssing/utils_validate.c

OBJS    = $(SRCS:.c=.o)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	make -C libft

clean:
	rm -f $(OBJS)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

.PHONY: all clean fclean re