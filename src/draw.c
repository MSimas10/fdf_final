/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 22:22:12 by msimek            #+#    #+#             */
/*   Updated: 2025/09/11 14:55:40 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

static void	bresenham_algo(t_bresenham *dot, t_pixel *pos_now,
		t_pixel *pos_next)
{
	dot->dx = abs(pos_next->x - pos_now->x);
	dot->dy = -1 * abs(pos_next->y - pos_now->y);
	if (pos_now->x <= pos_next->x)
		dot->sx = 1;
	else
		dot->sx = -1;
	if (pos_now->y <= pos_next->y)
		dot->sy = 1;
	else
		dot->sy = -1;
	dot->err = dot->dx + dot->dy;
	dot->x0 = pos_now->x;
	dot->y0 = pos_now->y;
}

void	draw_line(t_fdf *map_info, t_pixel *pos_now, t_pixel *pos_next)
{
	t_bresenham	dot;

	bresenham_algo(&dot, pos_now, pos_next);
	while (1)
	{
		if (dot.x0 < WIDTH && dot.x0 >= 0 && dot.y0 < HEIGHT && dot.y0 >= 0)
			mlx_put_pixel(map_info->image, dot.x0, dot.y0, colors(pos_now,
					pos_next));
		if (dot.x0 == pos_next->x && dot.y0 == pos_next->y)
			break ;
		if (2 * dot.err >= dot.dy && dot.x0 != pos_next->x)
		{
			dot.err += dot.dy;
			dot.x0 += dot.sx;
		}
		if (2 * dot.err <= dot.dx && dot.y0 != pos_next->y)
		{
			dot.err += dot.dx;
			dot.y0 += dot.sy;
		}
	}
}

void	horizontal(t_fdf *map_info, int x, int y)
{
	t_pixel	pos_now;
	t_pixel	pos_next;

	pos_now = pixel(map_info, x, y);
	pos_next = pixel(map_info, x + 1, y);
	draw_line(map_info, &pos_now, &pos_next);
}

void	vertical(t_fdf *map_info, int x, int y)
{
	t_pixel	pos_now;
	t_pixel	pos_next;

	pos_now = pixel(map_info, x, y);
	pos_next = pixel(map_info, x, y + 1);
	draw_line(map_info, &pos_now, &pos_next);
}
