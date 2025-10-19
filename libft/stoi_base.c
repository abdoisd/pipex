/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stoi_base.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:55:46 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 18:50:09 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	char_not_repeat(char *str, int str_len)
{
	int	i;
	int	j;

	i = 0;
	while (i < str_len)
	{
		j = i + 1;
		while (j < str_len)
		{
			if (str[i] == str[j])
				return (0);
			j++;
		}
		i++;
	}
	return (-1);
}

int	nb2_base(char c, char *base)
{
	int	i;

	i = 0;
	while (base[i])
	{
		if (c == base[i])
			return (i);
		i++;
	}
	return (-1);
}

int	skip_and_get_position_sign(char *str, int *p)
{
	int	i;
	int	m;

	i = 0;
	while (str[i] && ((((str[i] >= 9 && str[i] <= 13) || str[i] == 32))))
		i++;
	m = 1;
	while (str[i] && ((str[i] == 45 || str[i] == 43)))
	{
		if (str[i] == 45)
			m = -m;
		i++;
	}
	*p = i;
	return (m);
}

int	_stoi_base(char *str, char *base)
{
	int	nb;
	int	nb2;
	int	base_len;
	int	i;
	int	negative;

	if (str == NULL || base == NULL)
		return (0);
	nb = 0;
	i = 0;
	negative = skip_and_get_position_sign(str, &i);
	base_len = _str_len(base);
	if (base_len != 0)
	{
		nb2 = nb2_base(str[i], base);
		while (nb2 != -1)
		{
			nb = nb * base_len + nb2;
			i++;
			nb2 = nb2_base(str[i], base);
		}
	}
	return (nb * negative);
}
