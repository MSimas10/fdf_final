# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/11 22:11:34 by msimek            #+#    #+#              #
#    Updated: 2025/09/19 14:40:49 by msimek           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= fdf

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g

SRC_DIR		= src
OBJ_DIR		= obj
LIBFT_DIR	= libft
GNL_DIR		= get_next_line

MLX_DIR = /home/msimek/MLX42
MLX_FLAGS = -I$(MLX_DIR)/include -L$(MLX_DIR)/build -lmlx42 -ldl -lglfw -lm -pthread

SRC = libft/ft_strlen.c libft/ft_split.c libft/ft_atoi.c libft/ft_strncmp.c libft/ft_strtrim.c libft/ft_memset.c libft/ft_calloc.c libft/ft_putstr_fd.c \
      get_next_line/get_next_line.c get_next_line/get_next_line_utils.c \
      src/colors.c \
      src/draw.c \
      src/fnc_check.c \
      src/free.c \
      src/map_read.c \
      src/transform.c \
      src/map_utils.c \
      src/map_parser.c \
      src/fdf.c

OBJ = $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRC))

INCLUDES = -I. -I$(LIBFT_DIR) -I$(GNL_DIR) -I$(MLX_DIR)/include

all: $(NAME)


$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(MLX_FLAGS) -o $(NAME)


$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDES)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)


clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re