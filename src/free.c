/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 22:24:13 by msimek            #+#    #+#             */
/*   Updated: 2025/09/19 16:12:02 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

void	free_arr(char **arr)
{
	int	i;

	i = 0;
	if (arr == NULL)
		return ;
	while (arr[i] != NULL)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	free_fill(char **arr, char *line)
{
	free(line);
	free_arr(arr);
}

void	free_matrix(t_fdf *map_info)
{
	int	j;

	j = 0;
	if (map_info->matrix == NULL)
		return ;
	while (j < map_info->map_h)
	{
		if (map_info->matrix[j])
			free(map_info->matrix[j]);
		j++;
	}
	free(map_info->matrix);
	map_info->matrix = NULL;
}

void	handler_error(t_fdf *map_info, const char *msg, int err)
{
	if (msg)
	{
		ft_putstr_fd("Error: ", 2);
		ft_putstr_fd((char *)msg, 2);
		ft_putstr_fd("\n", 2);
	}
	if (err == 1)
		free_matrix(map_info);
	exit(EXIT_FAILURE);
}
