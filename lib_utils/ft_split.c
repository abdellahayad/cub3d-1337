/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:09:04 by aayad             #+#    #+#             */
/*   Updated: 2025/08/31 16:17:23 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int	count_words(const char *s, char c)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && in_word == 0)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
		{
			in_word = 0;
		}
		s++;
	}
	return (count);
}

static void	trim_bounds(const char *str, char delimiter, int *start, int *end)
{
	*start = 0;
	while (str[*start] && (str[*start] == ' ' || str[*start] == '\t'
			|| str[*start] == '\n' || str[*start] == '\r'))
		(*start)++;
	*end = *start;
	while (str[*end] && str[*end] != delimiter)
		(*end)++;
	while (*end > *start && (str[*end - 1] == ' ' || str[*end - 1] == '\t'
			|| str[*end - 1] == '\n' || str[*end - 1] == '\r'))
		(*end)--;
}

static char	*wordcopy(const char *str, char delimiter)
{
	char	*word;
	int		start;
	int		end;
	int		len;
	int		i;

	trim_bounds(str, delimiter, &start, &end);
	len = end - start;
	word = malloc((len + 1) * sizeof(char));
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = str[start + i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static char	**freearr(char **arr, int i)
{
	while (i >= 0)
	{
		free(arr[i]);
		i--;
	}
	free(arr);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;
	int		i;

	if (!s)
		return (NULL);
	arr = malloc((count_words(s, c) + 1) * sizeof(char *));
	if (!arr)
		return (NULL);
	i = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		if (*s)
		{
			arr[i] = wordcopy(s, c);
			if (!arr[i])
				return (freearr(arr, i));
			i++;
		}
		while (*s && *s != c)
			s++;
	}
	arr[i] = NULL;
	return (arr);
}
