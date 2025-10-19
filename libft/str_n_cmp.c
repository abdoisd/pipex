/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_n_cmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 20:14:09 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/28 20:14:31 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	_str_n_cmp(const char *str1, const char *str2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if (str1[i] && str2[i])
		{
			if (str1[i] != str2[i])
				return ((unsigned char)str1[i] - (unsigned char)str2[i]);
		}
		else if (str1[i] == 0 && str2[i] == 0)
			break ;
		else if (str1[i] == 0)
			return (-(unsigned char)str2[i]);
		else
			return ((unsigned char)str1[i]);
		i++;
	}
	return (0);
}
