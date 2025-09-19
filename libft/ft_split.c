/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msimek <msimek@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 01:07:17 by msimek            #+#    #+#             */
/*   Updated: 2024/11/15 09:29:23 by msimek           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_counting(char *s, char c)
{
	int	in_word;
	int	i;
	int	count;

	i = 0;
	count = 0;
	in_word = 0;
	while (s[i] != '\0')
	{
		if (s[i] != c && in_word == 0)
		{
			in_word = 1;
			count++;
		}
		else if (s[i] == c)
			in_word = 0;
		i++;
	}
	return (count);
}

static char	*ft_word(char *s, char c)
{
	char	*word;
	int		i;
	int		word_len;

	i = 0;
	word_len = 0;
	while (s[word_len] != c && s[word_len] != '\0')
		word_len++;
	word = (char *)malloc((word_len + 1) * sizeof(char));
	if (word == NULL)
		return (NULL);
	while (i < word_len)
	{
		word[i] = s[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static char	**ft_allocating(char *s, char **arr, int j, char c)
{
	arr[j] = ft_word(s, c);
	if (!arr[j])
	{
		while (j > 0)
		{
			free(arr[j - 1]);
			j--;
		}
		free(arr);
		return (NULL);
	}
	return (arr);
}

static char	*ft_splitting(char *s, char **arr, char c)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (s[i] != '\0')
	{
		while (s[i] != '\0' && s[i] == c)
			i++;
		if (s[i] != '\0')
		{
			if (ft_allocating((char *)&s[i], arr, j, c) == NULL)
				return (NULL);
			j++;
			while (s[i] != '\0' && s[i] != c)
				i++;
		}
	}
	arr[j] = NULL;
	return ((char *)arr);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;
	int		count;

	if (!s)
		return (NULL);
	count = ft_counting((char *)s, c);
	arr = (char **)malloc((count + 1) * sizeof(char *));
	if (arr == NULL)
		return (NULL);
	if (ft_splitting((char *)s, arr, c) == NULL)
		return (NULL);
	return (arr);
}
