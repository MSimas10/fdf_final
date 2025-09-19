/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   colors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 22:21:44 by msimek            #+#    #+#             */
/*   Updated: 2025/09/13 12:50:16 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

static int	hex_value(char c)
{
	if (c >= '0' && c <= '9')
		return (c - 48);
	else if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	else if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	else
	{
		ft_putstr_fd("color format error - add code to free\n", 2);
		exit(-1);
	}
	return (0);
}

int	hex_to_color(char *str)
{
	int	num;
	int	i;

	if (!str)
		return (0);
	if (ft_strncmp(str, "0x", 2) != 0 && ft_strncmp(str, "0X", 2) != 0)
	{
		ft_putstr_fd("colour format error - missing 0x\n", 2);
		exit(-1);
	}
	num = 0;
	i = 2;
	while (str[i])
	{
		num = num * 16 + hex_value(str[i]);
		i++;
	}
	return (num);
}

int	colors(t_pixel *pos_now, t_pixel *pos_next)
{
	if (pos_now->color != WHITE)
		return (pos_now->color);
	else if (pos_next->color != WHITE)
		return (pos_next->color);
	return (WHITE);
}
