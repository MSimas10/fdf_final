/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/21 07:19:41 by msimek            #+#    #+#             */
/*   Updated: 2025/07/24 15:43:10 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*process_buffer(char *save, char *buff, int num_bytes)
{
	char	*temp;

	buff[num_bytes] = '\0';
	temp = ft_strjoin(save, buff);
	if (save)
		free(save);
	return (temp);
}

char	*save_storage_read(int fd, char *save)
{
	char	*buff;
	int		num_bytes;

	buff = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buff)
		return (NULL);
	num_bytes = read(fd, buff, BUFFER_SIZE);
	while (num_bytes > 0)
	{
		save = process_buffer(save, buff, num_bytes);
		if (!save || ft_strchr(save, '\n'))
			break ;
		num_bytes = read(fd, buff, BUFFER_SIZE);
	}
	free(buff);
	if (num_bytes < 0)
	{
		if (save)
			free(save);
		return (NULL);
	}
	return (save);
}

char	*ft_line(char *save)
{
	int		i;
	char	*extracted_line;

	i = 0;
	if (!save || !save[i])
		return (NULL);
	while (save[i] && save[i] != '\n')
		i++;
	extracted_line = malloc((i + 2) * sizeof(char));
	if (extracted_line == NULL)
		return (NULL);
	i = 0;
	while (save[i] && save[i] != '\n')
	{
		extracted_line[i] = save[i];
		i++;
	}
	if (save[i] == '\n')
	{
		extracted_line[i] = save[i];
		i++;
	}
	extracted_line[i] = '\0';
	return (extracted_line);
}

char	*ft_save(char *save)
{
	int		i;
	char	*new_save;

	i = 0;
	if (!save)
		return (NULL);
	if (!save[i])
	{
		free(save);
		return (NULL);
	}
	while (save[i] && save[i] != '\n')
		i++;
	if (!save[i])
	{
		free(save);
		return (NULL);
	}
	new_save = ft_strdup(save + i + 1);
	free(save);
	return (new_save);
}

char	*get_next_line(int fd)
{
	static char	*save;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save = save_storage_read(fd, save);
	if (!save)
		return (NULL);
	line = ft_line(save);
	save = ft_save(save);
	return (line);
}
