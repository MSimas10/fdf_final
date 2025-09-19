/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transform.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 22:22:47 by msimek            #+#    #+#             */
/*   Updated: 2025/09/11 15:02:22 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

static void	calculate_zoom(t_fdf *map_info)
{
	if (map_info->map_h > 400)
		map_info->scale_factor = 1.0f;
	else if (map_info->map_h > 200)
		map_info->scale_factor = 1.5f;
	else if (map_info->map_h > 150)
		map_info->scale_factor = 3.0f;
	else if (map_info->map_h > 50)
		map_info->scale_factor = 5.0f;
	else if (map_info->map_h > 25)
		map_info->scale_factor = 10.0f;
	else
		map_info->scale_factor = 25.0f;
}

static void	calculate_z_range(t_fdf *map_info)
{
	int	current_z;
	int	min_z;
	int	max_z;

	calc(map_info, &current_z, &min_z, &max_z);
	map_info->max_z = max_z;
	map_info->min_z = min_z;
	if ((max_z - min_z) >= 100)
		map_info->z_scale = 0.5f;
	else if ((max_z - min_z) >= 10)
		map_info->z_scale = 1.5f;
	else
		map_info->z_scale = 10.0f;
}

void	prepare_map(t_fdf *map_info)
{
	calculate_zoom(map_info);
	calculate_z_range(map_info);
}

static void	iso_projection(t_pixel *p, t_fdf *map_info)
{
	float	prev_x;
	float	prev_y;

	p->x *= map_info->scale_factor;
	p->y *= map_info->scale_factor;
	p->z *= map_info->z_scale;
	prev_x = p->x;
	prev_y = p->y;
	p->x = (prev_x - prev_y) * cos(0.523599);
	p->y = (prev_x + prev_y) * sin(0.523599) - p->z;
	p->x += WIDTH * 3 / 6;
	p->y += HEIGHT * 1 / 5;
}

t_pixel	pixel(t_fdf *map_info, int x, int y)
{
	t_pixel	pixel;

	pixel.x = map_info->matrix[y][x].x;
	pixel.y = map_info->matrix[y][x].y;
	pixel.z = map_info->matrix[y][x].z;
	pixel.color = map_info->matrix[y][x].color;
	iso_projection(&pixel, map_info);
	return (pixel);
}
