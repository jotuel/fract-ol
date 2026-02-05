# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jtuomi <jtuomi@student.hive.fi>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/14 13:14:15 by jtuomi            #+#    #+#              #
#    Updated: 2025/02/10 00:31:58 by marvin           \__/    i                #
#                                                                              #
# **************************************************************************** #

AR = ar rcs
CC = emcc
TARGET_REPO = https://github.com/codam-coding-college/MLX42.git
INCLUDE_DIRS = libft
INCLUDE = Makefile
HEADERS	:= -I . -I mlx -pthread
CFLAGS = -O3 $(HEADERS)
MLX	:= MLX42
LIBS	:= -L $(MLX)/build -lmlx42 -L libft -lft -ldl -lglfw -pthread -lm
SRC = fractol.c \
	julia.c \
	fern.c \
	mandelbrot.c \
	hook.c \
	util.c
MAKE = make -C
NAME = web/demo.js
LIBS = ./MLX42/build/libmlx42.a \
	./libft/libft.a

all: $(NAME)
$(NAME): mlx libft/libft.a
	$(CC) $(CFLAGS) $(SRC) -o $(NAME) $(LIBS) -s USE_GLFW=3 -s USE_WEBGL2=1 -s FULL_ES3=1 -s WASM=1 \
	-s NO_EXIT_RUNTIME=1 -s EXPORTED_RUNTIME_METHODS='["ccall", "cwrap"]' -s ALLOW_MEMORY_GROWTH
libft/libft.a:
	emmake $(MAKE) libft all supp
mlx: $(MLX)
$(MLX):
	git clone $(TARGET_REPO) $@
	emcmake cmake $(MLX) -B $(MLX)/build
	$(MAKE) $(MLX)/build -j4

clean:
	$(MAKE) libft clean
	rm -f $(OBJ)
fclean: clean
	$(MAKE) libft fclean
	rm -rf $(MLX)
	rm -f $(NAME)
re: fclean all

.PHONY:
	all, libft, clean, flean, re, libmlx
