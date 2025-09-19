/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 00:37:10 by msimek            #+#    #+#             */
/*   Updated: 2025/09/19 15:48:47 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include "MLX42/MLX42.h"
# include "get_next_line/get_next_line.h"
# include "libft/libft.h"
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define WIDTH 1920
# define HEIGHT 1080
# define WHITE 0xFFFFFFFF

typedef struct s_pixel
{
	int				x;
	int				y;
	int				z;
	unsigned int	color;
}					t_pixel;

typedef struct s_fdf
{
	int				map_w;
	int				map_h;
	int				max_z;
	int				min_z;
	float			z_scale;
	float			scale_factor;
	mlx_t			*mlx_ptr;
	mlx_image_t		*image;
	t_pixel			**matrix;
}					t_fdf;

typedef struct s_bresenham
{
	int				x0;
	int				y0;
	int				dx;
	int				dy;
	int				sx;
	int				sy;
	int				err;
}					t_bresenham;

// map_read.c
int					ft_wordcount(char *s, char c);
void				read_map(t_fdf *map_info, char *filename);
int					open_map_file(char *filename);

// map_utils.c
void				*prep_matrix(char *line);
int					is_number(char *str);

// colors.c
int					hex_to_color(char *str);
int					colors(t_pixel *pos_now, t_pixel *pos_next);

// draw.c
void				draw_line(t_fdf *map_info, t_pixel *pos_now,
						t_pixel *pos_next);
void				horizontal(t_fdf *map_info, int x, int y);
void				vertical(t_fdf *map_info, int x, int y);

// transform.c
void				prepare_map(t_fdf *map_info);
t_pixel				pixel(t_fdf *map_info, int x, int y);

// free.c
void				free_arr(char **arr);
void				free_fill(char **arr, char *line);
void				free_matrix(t_fdf *map_info);
void				handler_error(t_fdf *map_info, const char *msg, int err);

// fdf.c
void				handle_input(void *param);
void				display(t_fdf *map_info, int x, int y);

// fnc_check.c
void				check_args(int argc);
void				check_malloc(void *ptr);
void				calc(t_fdf *map_info, int *current_z, int *min_z,
						int *max_z);

// map_parser.c
void				parse_pixel_data(t_fdf *map_info, t_pixel *dot,
						char *input);
void				make_dots(t_fdf *map_info, t_pixel *dot, char **tmp_matrix,
						int horiz);
t_pixel				*allocate_matrix_row(t_fdf *map_info, char *line,
						char **tmp_matrix);
void				process_map_line(t_fdf *map_info, char *line, int horiz);
void				matrix_load(t_fdf *map_info, char *filename);

#endif