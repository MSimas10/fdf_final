/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_read.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 08:42:05 by msimek            #+#    #+#             */
/*   Updated: 2025/09/13 14:34:59 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

int	ft_wordcount(char *s, char c)
{
	int	word;
	int	i;
	int	count;

	i = 0;
	count = 0;
	word = 0;
	while (s[i] != '\0')
	{
		if (s[i] != c && word == 0)
		{
			word = 1;
			count++;
		}
		else if (s[i] == c)
			word = 0;
		i++;
	}
	return (count);
}

int	open_map_file(char *filename)
{
	int	fd;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_putstr_fd("Error: cannot open map file\n", 2);
		exit(1);
	}
	return (fd);
}

static char	*read_and_trim_line(int fd)
{
	char	*line;
	char	*trimmed_line;

	line = get_next_line(fd);
	if (!line)
		return (NULL);
	trimmed_line = ft_strtrim(line, "\n");
	free(line);
	if (!trimmed_line)
	{
		write(2, "memory trimming fail\n", 21);
		exit(EXIT_FAILURE);
	}
	return (trimmed_line);
}

static void	row_width(t_fdf *map_info, int current_width, int *prev_width,
		int *width_error)
{
	if (map_info->map_h > 0)
	{
		if (current_width != *prev_width)
			*width_error = 1;
	}
	else
		*prev_width = current_width;
}

void	read_map(t_fdf *map_info, char *filename)
{
	char	*trimmed_line;
	int		prev_width;
	int		width_error;
	int		fd;

	prev_width = 0;
	width_error = 0;
	map_info->map_h = 0;
	fd = open_map_file(filename);
	trimmed_line = read_and_trim_line(fd);
	while (trimmed_line != NULL)
	{
		map_info->map_w = ft_wordcount(trimmed_line, ' ');
		row_width(map_info, map_info->map_w, &prev_width, &width_error);
		free(trimmed_line);
		map_info->map_h++;
		trimmed_line = read_and_trim_line(fd);
	}
	close(fd);
	if (width_error)
	{
		write(2, "Inconsistent row widths in map file.\n", 38);
		exit(EXIT_FAILURE);
	}
}
