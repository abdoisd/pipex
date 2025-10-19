/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_len.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/25 14:55:53 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/25 14:55:53 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	_str_len(char *str)
{
	int	str_len;

	if (str == NULL)
		return (-1);
	str_len = 0;
	while (str[str_len])
		str_len++;
	return (str_len);
}
