/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42prague.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 22:24:48 by msimek            #+#    #+#             */
/*   Updated: 2025/09/19 16:28:48 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

void	handle_input(void *param)
{
	t_fdf	*map_info;

	map_info = (t_fdf *)param;
	if (mlx_is_key_down(map_info->mlx_ptr, MLX_KEY_ESCAPE))
		mlx_close_window(map_info->mlx_ptr);
}

static void	init_window(t_fdf *map_info)
{
	map_info->mlx_ptr = mlx_init(WIDTH, HEIGHT, "FDF - MLX42 Window", true);
	if (!map_info->mlx_ptr)
	{
		ft_putstr_fd("Failed to init MLX42\n", 2);
		free(map_info);
		exit(1);
	}
}

static void	init_image(t_fdf *map_info)
{
	map_info->image = mlx_new_image(map_info->mlx_ptr, WIDTH, HEIGHT);
	if (!map_info->image)
	{
		ft_putstr_fd("Failed to create image\n", 2);
		mlx_terminate(map_info->mlx_ptr);
		free(map_info);
		exit(1);
	}
}

void	display(t_fdf *map_info, int x, int y)
{
	init_window(map_info);
	init_image(map_info);
	while (y < map_info->map_h)
	{
		x = 0;
		while (x < map_info->map_w)
		{
			if (x < map_info->map_w - 1)
				horizontal(map_info, x, y);
			if (y < map_info->map_h - 1)
				vertical(map_info, x, y);
			x++;
		}
		y++;
	}
	if (mlx_image_to_window(map_info->mlx_ptr, map_info->image, 0, 0) < 0)
	{
		ft_putstr_fd("Failed to attach image to window\n", 2);
		mlx_terminate(map_info->mlx_ptr);
		free(map_info);
		return ;
	}
	mlx_loop_hook(map_info->mlx_ptr, handle_input, map_info);
	mlx_loop(map_info->mlx_ptr);
	mlx_terminate(map_info->mlx_ptr);
}

int	main(int argc, char **argv)
{
	t_fdf	map_info;
	int		x;
	int		y;
	int		len;

	x = 0;
	y = 0;
	check_args(argc);
	len = ft_strlen(argv[1]);
	if (len < 4 || ft_strncmp(argv[1] + len - 4, ".fdf", 4) != 0)
		handler_error(&map_info, "Invalid file extension", 0);
	ft_memset(&map_info, 0, sizeof(t_fdf));
	read_map(&map_info, argv[1]);
	if (map_info.map_h == 0 || map_info.map_w == 0)
		handler_error(&map_info, "Error: empty or invalid file.", 0);
	map_info.matrix = ft_calloc(map_info.map_h, sizeof(t_pixel *));
	if (map_info.matrix == NULL)
		handler_error(&map_info, "Failed to allocate matrix.", 0);
	matrix_load(&map_info, argv[1]);
	prepare_map(&map_info);
	display(&map_info, x, y);
	free_matrix(&map_info);
	return (0);
}
