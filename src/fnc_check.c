/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fnc_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 07:45:57 by msimek            #+#    #+#             */
/*   Updated: 2025/09/13 11:34:32 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

void	check_args(int argc)
{
	if (argc != 2)
	{
		ft_putstr_fd("Usage: ./fdf map_file\n", 2);
		exit(1);
	}
}

void	check_malloc(void *ptr)
{
	if (!ptr)
	{
		ft_putstr_fd("Fail memory\n", 2);
		exit(1);
	}
}

void	calc(t_fdf *map_info, int *current_z, int *min_z, int *max_z)
{
	int	y;
	int	x;

	*min_z = map_info->matrix[0][0].z;
	*max_z = map_info->matrix[0][0].z;
	y = 0;
	while (y < map_info->map_h)
	{
		x = 0;
		while (x < map_info->map_w)
		{
			*current_z = map_info->matrix[y][x].z;
			if (*current_z < *min_z)
				*min_z = *current_z;
			if (*current_z > *max_z)
				*max_z = *current_z;
			x++;
		}
		y++;
	}
}
