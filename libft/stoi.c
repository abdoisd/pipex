/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:55:50 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 18:54:49 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	_stoi_h(char *str, int *i, int *s)
{
	int		nine;
	int		res;

	res = 0;
	while (str[*i] == ' ')
		(*i)++;
	if (str[*i] == '+' || str[*i] == '-')
	{
		if (str[*i] == '-')
		{
			*s = -1;
			++*i;
		}
	}
	while (str[*i] && str[*i] == '0')
		(*i)++;
	nine = -1;
	while (str[*i] && _is_digit(str[*i]) && ++nine < 9)
		res = res * 10 + (str[(*i)++] - '0');
	return (res);
}

long long	_stoi(char *str)
{
	int	i;
	int	res;
	int	s;

	i = 0;
	s = 1;
	if (str == NULL)
		return (10000000000);
	res = _stoi_h(str, &i, &s);
	if (str[i] && _is_digit(str[i]))
	{
		if (res > 214748364)
			return (10000000000);
		else
		{
			if (str[i + 1] && _is_digit(str[i + 1]))
				return (10000000000);
			if (s == 1 && res == 214748364 && str[i] > '7')
				return (10000000000);
			if (s == -1 && res == 214748364 && str[i] > '8')
				return (10000000000);
			res = res * 10 + (str[i] - '0');
		}
	}
	return (res * s);
}
