/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 14:14:25 by msimek            #+#    #+#             */
/*   Updated: 2025/09/19 16:15:30 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	parse_pixel_data(t_fdf *map_info, t_pixel *dot, char *input)
{
	char	**z_arr;

	z_arr = ft_split(input, ',');
	if (!z_arr)
		handler_error(map_info, "Failed to split (malformed input)", 1);
	if (!is_number(z_arr[0]))
	{
		free_arr(z_arr);
		z_arr = NULL;
		handler_error(map_info, "Invalid altitude value in map", 1);
	}
	dot->z = ft_atoi(z_arr[0]);
	if (z_arr[1] != NULL)
	{
		dot->color = (hex_to_color(z_arr[1]) << 8) | 0xFF;
	}
	else
	{
		dot->color = WHITE;
	}
	free_arr(z_arr);
}

void	make_dots(t_fdf *map_info, t_pixel *dot, char **tmp_matrix, int horiz)
{
	int	pos;

	pos = 0;
	while (tmp_matrix[pos])
	{
		if (pos >= map_info->map_w)
			handler_error(map_info, "Row has more columns than expected", 1);
		dot[pos].x = pos;
		dot[pos].y = horiz;
		parse_pixel_data(map_info, &dot[pos], tmp_matrix[pos]);
		pos++;
	}
}

t_pixel	*allocate_matrix_row(t_fdf *map_info, char *line, char **tmp_matrix)
{
	t_pixel	*row;

	row = ft_calloc(map_info->map_w, sizeof(t_pixel));
	if (!row)
	{
		free_fill(tmp_matrix, line);
		handler_error(map_info, "Matrix row allocation failed", 1);
	}
	return (row);
}

void	process_map_line(t_fdf *map_info, char *line, int horiz)
{
	char	**tmp_matrix;

	tmp_matrix = prep_matrix(line);
	if (!tmp_matrix || !tmp_matrix[0])
		handler_error(map_info, "Empty or malformed line in map", 1);
	map_info->matrix[horiz] = allocate_matrix_row(map_info, line, tmp_matrix);
	make_dots(map_info, map_info->matrix[horiz], tmp_matrix, horiz);
	free_fill(tmp_matrix, line);
}

void	matrix_load(t_fdf *map_info, char *filename)
{
	int		fd;
	char	*line;
	int		horiz;

	fd = open_map_file(filename);
	horiz = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (horiz >= map_info->map_h)
		{
			free(line);
			handler_error(map_info, "Too many rows in map", 1);
		}
		process_map_line(map_info, line, horiz);
		horiz++;
		line = get_next_line(fd);
	}
	close(fd);
	if (horiz != map_info->map_h)
		handler_error(map_info, "Number of rows does not match map_h", 1);
}
