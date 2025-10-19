/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:55:42 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 18:51:50 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	_nbr_words(char *str, char *set)
{
	int	res;
	int	i;

	if (str == NULL)
		return (-1);
	i = 0;
	res = 0;
	while (str[i])
	{
		while (_char_is_in_str(str[i], set))
			i++;
		if (str[i])
			res++;
		while (str[i] && !_char_is_in_str(str[i], set))
			i++;
	}
	return (res);
}

static char	*get_word(char *word_pos, char *set)
{
	char	*word;
	int		word_len;
	int		i;

	if (word_pos == NULL)
		return (NULL);
	word_len = 0;
	while (word_pos[word_len] && !_char_is_in_str(word_pos[word_len], set))
		word_len++;
	word = malloc(word_len + 1);
	if (word == NULL)
		return (NULL);
	i = 0;
	while (i < word_len)
	{
		word[i] = word_pos[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static char	**free_words(char **res, int res_i)
{
	int	i;

	if (*res == NULL)
		return (NULL);
	i = 0;
	while (i < res_i)
		free(res[i++]);
	free(res);
	return (NULL);
}

static char	**split_words(char *str, char **res, char *set)
{
	int		i;
	int		res_i;

	i = 0;
	res_i = 0;
	while (str[i])
	{
		while (_char_is_in_str(str[i], set))
			i++;
		if (str[i])
		{
			res[res_i] = get_word(str + i, set);
			if (res[res_i] == NULL)
				return (free_words(res, res_i));
			res_i++;
		}
		while (str[i] && !_char_is_in_str(str[i], set))
			i++;
	}
	res[res_i] = 0;
	return (res);
}

char	**_split(char *str, char *set)
{
	char	**res;
	int		nbr_words;

	if (str == NULL || set == NULL)
		return (NULL);
	nbr_words = _nbr_words(str, set);
	if (nbr_words == -1)
		return (NULL);
	res = malloc(sizeof(char *) * (nbr_words + 1));
	if (res == NULL)
		return (NULL);
	res = split_words(str, res, set);
	return (res);
}
